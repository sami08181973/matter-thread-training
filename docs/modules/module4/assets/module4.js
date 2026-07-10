/**
 * Module 4 GUI — Matter Embedded Development
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const PLATFORMS = [
  { id: "esp32", name: "ESP32", sdk: "ESP-IDF + esp-matter", build: "idf.py build flash", example: "esp-matter/examples/light" },
  { id: "nrf", name: "nRF52840", sdk: "nRF Connect SDK", build: "west build -b nrf52840dk", example: "nrf/samples/matter/light_switch" },
  { id: "cloud", name: "Cloud VHW", sdk: "MTT C Reference", build: "cmake --build build", example: "mtt_module4_lab" },
];

const BUILD_STEPS = ["Configure", "Compile", "Link", "Flash", "Monitor"];

let selectedPlatform = "cloud";
let buildStep = -1;
let counter = 0;

function renderSdkStack() {
  const el = document.getElementById("sdk-stack");
  if (!el) return;
  el.innerHTML = `
    <div class="layer-app">Application — product logic, GPIO, custom clusters</div>
    <div class="layer-cluster">Clusters — On/Off, Level, Custom 0xFFF1FC00</div>
    <div class="layer-cluster">Interaction Model — read / write / invoke / subscribe</div>
    <div class="layer-transport">Matter Transport — CASE/PASE, UDP :5540</div>
    <div class="layer-transport">IPv6 — Thread / Wi-Fi / Ethernet</div>
    <div class="layer-hal">RTOS + HAL — FreeRTOS (ESP) / Zephyr (Nordic)</div>
  `;
}

function renderPlatformGrid() {
  const el = document.getElementById("platform-grid");
  if (!el) return;
  el.innerHTML = PLATFORMS.map((p) => `
    <div class="platform-card${p.id === selectedPlatform ? " selected" : ""}" data-id="${p.id}">
      <h4>${p.name}</h4>
      <p><strong>SDK:</strong> ${p.sdk}</p>
      <p><code>${p.build}</code></p>
      <small>${p.example}</small>
    </div>
  `).join("");

  el.querySelectorAll(".platform-card").forEach((card) => {
    card.addEventListener("click", () => {
      selectedPlatform = card.dataset.id;
      renderPlatformGrid();
      renderBuildPipeline();
    });
  });
}

function renderBuildPipeline() {
  const el = document.getElementById("build-pipeline");
  if (!el) return;
  el.innerHTML = BUILD_STEPS.map((name, i) => {
    const cls = i <= buildStep ? "build-step done" : "build-step";
    const arrow = i < BUILD_STEPS.length - 1 ? '<span class="flow-arrow">→</span>' : "";
    return `<div class="${cls}">${name}</div>${arrow}`;
  }).join("");
}

function renderClusterTree() {
  const el = document.getElementById("cluster-tree");
  if (!el) return;
  el.innerHTML = `Node 0xEEFF001122334455
  Endpoint 1
    Cluster 0x0006 — OnOff
    Cluster 0x0008 — LevelControl
    Cluster 0x0402 — TempMeasurement
    <span class="custom">Cluster 0xFFF1FC00 — TrainingLab (custom)</span>
      Attribute TrainingCounter (uint32)
      Command ResetCounter
      Event CounterRollover`;
}

function updateCounter() {
  const el = document.getElementById("counter-value");
  if (el) el.textContent = String(counter);
}

function bindCustomClusterControls() {
  const inc = document.getElementById("btn-increment");
  const reset = document.getElementById("btn-reset");
  const build = document.getElementById("btn-build");

  if (inc) inc.addEventListener("click", () => {
    if (counter === 4294967295) counter = 0;
    else counter++;
    updateCounter();
  });

  if (reset) reset.addEventListener("click", () => {
    counter = 0;
    updateCounter();
  });

  if (build) build.addEventListener("click", () => {
    buildStep = -1;
    renderBuildPipeline();
    let i = 0;
    const timer = setInterval(() => {
      buildStep = i;
      renderBuildPipeline();
      i++;
      if (i >= BUILD_STEPS.length) clearInterval(timer);
    }, 400);
  });
}

document.addEventListener("DOMContentLoaded", () => {
  renderSdkStack();
  renderPlatformGrid();
  renderBuildPipeline();
  renderClusterTree();
  bindCustomClusterControls();
  updateCounter();
});
