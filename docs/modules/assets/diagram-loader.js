/**
 * Inject module diagram HTML and render Mermaid
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */
document.addEventListener("DOMContentLoaded", function () {
  var host = document.getElementById("module-diagrams");
  if (!host || !window.MTT_MODULE_DIAGRAMS) return;

  if (typeof mermaid !== "undefined") {
    mermaid.initialize({
      startOnLoad: false,
      theme: "neutral",
      securityLevel: "loose",
      flowchart: { curve: "basis", htmlLabels: true },
    });
  }

  host.innerHTML = window.MTT_MODULE_DIAGRAMS;

  if (typeof mermaid !== "undefined") {
    mermaid.run({ nodes: host.querySelectorAll(".mermaid") });
  }
});
