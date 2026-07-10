/**
 * Mermaid diagram initializer — Modules 1–8
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */
(function () {
  if (typeof mermaid === "undefined") return;
  mermaid.initialize({
    startOnLoad: true,
    theme: "neutral",
    securityLevel: "loose",
    flowchart: { curve: "basis", htmlLabels: true },
    sequence: { actorMargin: 50, messageMargin: 35 },
  });
})();
