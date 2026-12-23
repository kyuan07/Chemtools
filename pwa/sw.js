// Service worker: saves the whole app on the device so it works offline.
// scripts/build-site.sh fills in VERSION and FILES on every build.
// A new VERSION makes the browser install a fresh copy and delete the old one.
const VERSION = "__VERSION__";
const FILES = __FILES__;
const CACHE = "chemtools-" + VERSION;

self.addEventListener("install", event => {
  event.waitUntil(
    caches.open(CACHE)
      .then(cache => cache.addAll(FILES))
      .then(() => self.skipWaiting())
  );
});

self.addEventListener("activate", event => {
  event.waitUntil(
    caches.keys()
      .then(keys => Promise.all(
        keys.filter(k => k.startsWith("chemtools-") && k !== CACHE).map(k => caches.delete(k))))
      .then(() => self.clients.claim())
  );
});

self.addEventListener("fetch", event => {
  const req = event.request;
  if (req.method !== "GET" || !req.url.startsWith(self.registration.scope)) return;

  if (req.mode === "navigate") {
    // the page itself: try the network first (gets updates), fall back to the saved copy offline
    event.respondWith(
      fetch(req).catch(() => caches.match("./", { ignoreSearch: true }))
    );
    return;
  }
  // everything else (JS, CSS, wasm, icons): use the saved copy, else the network
  event.respondWith(
    caches.match(req).then(hit => hit || fetch(req))
  );
});
