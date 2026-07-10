/**
 * Module 3 GUI — Commissioning & Interaction Model
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const COMMISSION_PHASES = [
  "BLE Discovery",
  "QR / Manual",
  "PASE Session",
  "Network Config",
  "CASE Session",
  "Operational",
];

const QR_PAYLOAD = "MT:Y.K90SJ.5489G0020202021384008002FFF1";
const MANUAL_CODE = "384020202021";

let currentPhase = 0;
let plugOn = false;
let selectedController = "chip";

function renderCommissionFlow() {
  const el = document.getElementById("commission-flow");
  if (!el) return;
  el.innerHTML = COMMISSION_PHASES.map((name, i) => {
    const arrow = i < COMMISSION_PHASES.length - 1 ? '<span class="flow-arrow">→</span>' : "";
    const cls = i <= currentPhase ? "flow-step active" : "flow-step";
    return `<div class="${cls}">${name}</div>${arrow}`;
  }).join("");
}

function renderQrPanel() {
  const qrEl = document.getElementById("qr-payload");
  const manualEl = document.getElementById("manual-code");
  if (qrEl) qrEl.textContent = QR_PAYLOAD;
  if (manualEl) manualEl.textContent = MANUAL_CODE;
}

function bindControllerPicker() {
  const el = document.getElementById("controller-picker");
  if (!el) return;
  el.querySelectorAll(".controller-btn").forEach((btn) => {
    btn.addEventListener("click", () => {
      el.querySelectorAll(".controller-btn").forEach((b) => b.classList.remove("selected"));
      btn.classList.add("selected");
      selectedController = btn.dataset.id;
      logInteraction(`Controller: ${btn.textContent.trim()} selected`);
    });
  });
}

function logInteraction(msg, type) {
  const log = document.getElementById("interaction-log");
  if (!log) return;
  const cls = type || "";
  const line = document.createElement("div");
  if (cls) line.className = cls;
  line.textContent = `[${new Date().toLocaleTimeString()}] ${msg}`;
  log.appendChild(line);
  log.scrollTop = log.scrollHeight;
}

function updatePlugGui() {
  const icon = document.getElementById("plug-icon");
  const label = document.getElementById("plug-state");
  if (icon) icon.classList.toggle("on", plugOn);
  if (label) label.textContent = plugOn ? "On" : "Off";
}

function bindCommissionButton() {
  const btn = document.getElementById("btn-commission");
  if (!btn) return;
  btn.addEventListener("click", () => {
    currentPhase = 0;
    renderCommissionFlow();
    logInteraction("BLE discovery — MTT-SmartPlug disc=3840", "read");

    const steps = [
      () => logInteraction("QR scanned / Manual code entered", "read"),
      () => logInteraction("PASE session established (SPAKE2+)", "invoke"),
      () => logInteraction("Thread network credentials provisioned", "invoke"),
      () => logInteraction("CASE operational session established", "invoke"),
      () => {
        logInteraction("Smart Plug commissioned into fabric", "subscribe");
        plugOn = false;
        updatePlugGui();
      },
    ];

    let i = 0;
    const timer = setInterval(() => {
      currentPhase = i + 1;
      renderCommissionFlow();
      if (i < steps.length) steps[i++]();
      else clearInterval(timer);
    }, 600);
  });
}

function bindPlugControls() {
  const onBtn = document.getElementById("btn-plug-on");
  const offBtn = document.getElementById("btn-plug-off");
  if (onBtn) onBtn.addEventListener("click", () => {
    plugOn = true;
    updatePlugGui();
    logInteraction("Invoke On — cluster 0x0006 command 0x0001", "invoke");
    logInteraction("Read OnOff attribute 0x0000 → true", "read");
  });
  if (offBtn) offBtn.addEventListener("click", () => {
    plugOn = false;
    updatePlugGui();
    logInteraction("Invoke Off — cluster 0x0006 command 0x0000", "invoke");
    logInteraction("Read OnOff attribute 0x0000 → false", "read");
  });
}

document.addEventListener("DOMContentLoaded", () => {
  renderCommissionFlow();
  renderQrPanel();
  bindControllerPicker();
  bindCommissionButton();
  bindPlugControls();
  updatePlugGui();
});
