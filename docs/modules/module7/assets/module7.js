/**
 * Module 7 GUI — Security, OTA & Debugging
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

let paseEstablished = false;
let caseEstablished = false;
let otaPercent = 0;

function updateSecurityStatus() {
  const el = document.getElementById("security-status");
  if (!el) return;
  if (caseEstablished) {
    el.textContent = "Phase: Operational (CASE) — encrypted UDP :5540";
  } else if (paseEstablished) {
    el.textContent = "Phase: Commissioning (PASE) — setup PIN verified";
  } else {
    el.textContent = "Phase: Idle — click Secure Commission";
  }
}

function updateSessionBoxes() {
  const pase = document.getElementById("pase-box");
  const caseBox = document.getElementById("case-box");
  if (pase) {
    pase.textContent = paseEstablished ? "PASE: established ✓" : "PASE: not established";
    pase.classList.toggle("active", paseEstablished);
  }
  if (caseBox) {
    caseBox.textContent = caseEstablished ? "CASE: established ✓" : "CASE: not established";
    caseBox.classList.toggle("active", caseEstablished);
  }
}

function updateOtaBar() {
  const fill = document.getElementById("ota-fill");
  if (fill) fill.style.width = `${otaPercent}%`;
}

function appendConsole(msg) {
  const el = document.getElementById("debug-console");
  if (el) el.textContent += `\n> ${msg}`;
}

function bindControls() {
  const commBtn = document.getElementById("btn-secure-commission");
  const encBtn = document.getElementById("btn-encrypt");
  const otaBtn = document.getElementById("btn-ota");
  const diagBtn = document.getElementById("btn-diagnose");

  if (commBtn) commBtn.addEventListener("click", () => {
    paseEstablished = true;
    appendConsole("PASE session established (SPAKE2+ stub)");
    setTimeout(() => {
      caseEstablished = true;
      appendConsole("CASE session established (NOC verified)");
      updateSecurityStatus();
      updateSessionBoxes();
    }, 400);
    updateSecurityStatus();
    updateSessionBoxes();
  });

  if (encBtn) encBtn.addEventListener("click", () => {
    if (!caseEstablished) {
      appendConsole("ERR: CASE required before encrypt");
      return;
    }
    appendConsole("AES-CCM encrypt → Matter Invoke On/Off cluster");
    appendConsole("Decrypt verified — secure communication OK");
  });

  if (otaBtn) otaBtn.addEventListener("click", () => {
    otaPercent = 0;
    updateOtaBar();
    const stages = ["Downloading", "Verifying SHA-256", "Applying", "Complete"];
    let i = 0;
    const tick = () => {
      if (i >= stages.length) return;
      otaPercent = ((i + 1) / stages.length) * 100;
      appendConsole(`OTA ${stages[i]} — ${Math.round(otaPercent)}%`);
      updateOtaBar();
      i += 1;
      if (i < stages.length) setTimeout(tick, 500);
    };
    tick();
  });

  if (diagBtn) diagBtn.addEventListener("click", () => {
    appendConsole("Diagnose Thread: check PAN/channel/network key");
    appendConsole("Wireshark filter: thread.mle");
    appendConsole("matter_diag_troubleshoot_commission() checklist");
  });
}

document.addEventListener("DOMContentLoaded", () => {
  updateSecurityStatus();
  updateSessionBoxes();
  bindControls();
});
