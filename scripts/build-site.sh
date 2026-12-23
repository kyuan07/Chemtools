#!/usr/bin/env bash
# Builds site/chemtools/: the Webstudio export (web/) + the WebAssembly build,
# with absolute paths rewritten so it works under projects.kyuan.ca/chemtools/
# Run from the repo root after `cmake --build build-wasm`.
set -euo pipefail
BASE=chemtools
OUT="site/$BASE"
ROOT="$(pwd)"

for f in web/index.html build-wasm/chemtools.js build-wasm/chemtools.wasm pwa/manifest.webmanifest pwa/sw.js; do
  [[ -f "$f" ]] || { echo "ERROR: $f missing (run the wasm build first?)" >&2; exit 1; }
done

rm -rf site && mkdir -p "$OUT"
cp -r web/. "$OUT/" && rm -rf "$OUT/.vite"
cp build-wasm/chemtools.js build-wasm/chemtools.wasm "$OUT/"

cd "$OUT"
mapfile -t JS < <(find assets -name '*.js')

# 1+2: absolute links in the HTML/JS: "/assets/..." and "/chemtools.js"
sed -i "s#\"/assets/#\"/$BASE/assets/#g; s#\"/chemtools\.js\"#\"/$BASE/chemtools.js\"#g" index.html "${JS[@]}"

# 3: Vite's preload helper  function(e){return"/"+e}
sed -i "s#function(\([a-z]\)){return\"/\"+\1}#function(\1){return\"/$BASE/\"+\1}#" "${JS[@]}"

# safety checks: fail loudly if a future Webstudio export no longer matches the rewrites
if grep -qE 'function\([a-z]\)\{return"/"\+[a-z]\}' "${JS[@]}"; then
  echo "ERROR: preload path not rewritten - check the Webstudio export" >&2; exit 1
fi
if grep -qE '"/(assets/|chemtools\.js")' index.html "${JS[@]}"; then
  echo "ERROR: a root-relative path is left over - check the Webstudio export" >&2; exit 1
fi

# --- installable app (PWA): manifest, icons, offline service worker ---
cp "$ROOT/pwa/manifest.webmanifest" .
cp -r "$ROOT/pwa/icons" .

# add the manifest, home screen icon, service worker registration and saved light/dark choice to <head>
[[ $(grep -o '</head>' index.html | wc -l) -eq 1 ]] || { echo "ERROR: expected exactly one </head> in index.html" >&2; exit 1; }
HEAD_TAGS="<link rel=\"manifest\" href=\"/$BASE/manifest.webmanifest\">\
<link rel=\"apple-touch-icon\" href=\"/$BASE/icons/apple-touch-icon.png\">\
<meta name=\"theme-color\" media=\"(prefers-color-scheme: light)\" content=\"#f8f9fa\">\
<meta name=\"theme-color\" media=\"(prefers-color-scheme: dark)\" content=\"#212529\">\
<meta name=\"apple-mobile-web-app-capable\" content=\"yes\">\
<meta name=\"mobile-web-app-capable\" content=\"yes\">\
<meta name=\"apple-mobile-web-app-title\" content=\"Chemtools\">\
<script>if(\"serviceWorker\" in navigator)addEventListener(\"load\",()=>navigator.serviceWorker.register(\"/$BASE/sw.js\"))</script>\
<script>try{var t=localStorage.getItem(\"theme\");if([\"light\",\"dark\"].indexOf(t)>=0){document.documentElement.dataset.theme=t;document.querySelectorAll('meta[name=theme-color]').forEach(function(m){m.content=t==\"dark\"?\"#212529\":\"#f8f9fa\"})}}catch(e){}</script>"
[[ "$HEAD_TAGS" != *"|"* ]] || { echo "ERROR: HEAD_TAGS must not contain | (it is the sed separator below)" >&2; exit 1; }
sed -i "s|</head>|${HEAD_TAGS}</head>|" index.html   # | as separator: the tags contain # and /

# service worker: list every file to save offline + a version that changes whenever any file changes
python3 -I - "$ROOT/pwa/sw.js" <<'EOF'
import hashlib, json, os, sys, urllib.parse
files = sorted(os.path.join(d, f)[2:] for d, _, fs in os.walk(".") for f in fs)
h = hashlib.sha256()
for f in files:
    h.update(f.encode()); h.update(open(f, "rb").read())
urls = ["./"] + [urllib.parse.quote(f, safe="/()!*'~-._") for f in files if f != "index.html"]
sw = open(sys.argv[1]).read()
sw = sw.replace('"__VERSION__"', json.dumps(h.hexdigest()[:12])).replace("__FILES__", json.dumps(urls, indent=2))
open("sw.js", "w").write(sw)
print(f"Service worker version {h.hexdigest()[:12]}, {len(urls)} files cached for offline use")
EOF

echo "Built $OUT"
