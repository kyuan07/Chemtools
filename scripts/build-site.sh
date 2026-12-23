#!/usr/bin/env bash
# Builds site/chemtools/: the Webstudio export (web/) + the WebAssembly build,
# with absolute paths rewritten so it works under projects.kyuan.ca/chemtools/
# Run from the repo root after `cmake --build build-wasm`.
set -euo pipefail
BASE=chemtools
OUT="site/$BASE"

for f in web/index.html build-wasm/chemtools.js build-wasm/chemtools.wasm; do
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
echo "Built $OUT"
