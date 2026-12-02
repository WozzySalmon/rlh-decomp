#!/usr/bin/env python3
"""Generate a self-contained offline HTML function progress heatmap for Run Like Hell (PS2).

Reads build/status.tsv (produced by scripts/status.py) and writes an interactive
HTML heatmap showing every game function in binary address order.

Usage:
  scripts/progress_map.py [STATUS_TSV] [-o OUT_HTML]

Defaults:
  STATUS_TSV  build/status.tsv
  -o          build/progress.html
"""
import argparse
import csv
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_TSV = ROOT / "build/status.tsv"
DEFAULT_OUT = ROOT / "build/progress.html"

STATE_CODES = {
    "match": 0,
    "match-forced": 1,
    "replays-all": 2,
    "replays-part": 3,
    "unchecked": 4,
    "inside": 5,
    "missing": 6,
}


def build_payload(tsv_path: Path) -> dict:
    fns = []
    counts = {k: 0 for k in STATE_CODES}
    bytes_by = {k: 0 for k in STATE_CODES}
    total_bytes = 0

    with tsv_path.open("r", encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            st = r["state"]
            code = STATE_CODES.get(st, 6)
            addr = int(r["address"], 16)
            size = int(r["bytes"] or 0)
            wd = int(r["words_differ"]) if (r.get("words_differ") or "").strip() != "" else -1
            ins = int(r.get("instructions") or 0)
            ran = int(r.get("ran") or 0)
            br = int(r.get("branches") or 0)
            bw = int(r.get("both_ways") or 0)
            cited = 1 if (r.get("cited") or "").strip() else 0
            part = r.get("part") or ""
            fname = r.get("file") or ""

            counts[st] = counts.get(st, 0) + 1
            bytes_by[st] = bytes_by.get(st, 0) + size
            total_bytes += size
            # Compact tuple: [addr, name, size, state_code, file, words_differ, ins, ran, br, bw, cited, part]
            fns.append([addr, r["name"], size, code, fname, wd, ins, ran, br, bw, cited, part])

    fns.sort(key=lambda x: x[0])
    return {
        "generated": datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC"),
        "total_fns": len(fns),
        "total_bytes": total_bytes,
        "counts": counts,
        "bytes_by": bytes_by,
        "fns": fns,
    }


HTML_TEMPLATE = """<!DOCTYPE html>
<html lang="en" data-theme="dark">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Run Like Hell (PS2, SLUS-20037) — Function Progress Map</title>
<style>
  :root {
    --bg: #0d1117;
    --surface: #161b22;
    --surface-2: #0b0f14;
    --border: #262c36;
    --fg: #e6edf3;
    --muted: #8b949e;
    --st-match: #2ea043;
    --st-forced: #22b8cf;
    --st-rep-all: #58a6ff;
    --st-rep-part: #d29922;
    --st-unchecked: #f85149;
    --st-inside: #8957e5;
    --st-missing: #21262d;
    --accent: #58a6ff;
    --radius: 8px;
    --mono: ui-monospace, SFMono-Regular, Menlo, Consolas, monospace;
    --sans: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
  }
  [data-theme="light"] {
    --bg: #f6f8fa;
    --surface: #ffffff;
    --surface-2: #f0f3f6;
    --border: #d0d7de;
    --fg: #1f2328;
    --muted: #656d76;
    --st-match: #2da44e;
    --st-forced: #0891b2;
    --st-rep-all: #0969da;
    --st-rep-part: #bf8700;
    --st-unchecked: #cf222e;
    --st-inside: #8250df;
    --st-missing: #d8dee4;
    --accent: #0969da;
  }

  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    background: var(--bg);
    color: var(--fg);
    font-family: var(--sans);
    font-size: 13px;
    line-height: 1.45;
    padding: 20px 16px 40px;
  }
  .page {
    max-width: 1400px;
    margin: 0 auto;
    display: flex;
    flex-direction: column;
    gap: 16px;
  }
  header {
    display: flex;
    justify-content: space-between;
    align-items: flex-end;
    flex-wrap: wrap;
    gap: 12px;
  }
  h1 { font-size: 18px; font-weight: 650; letter-spacing: -0.01em; }
  .subtitle { font-size: 12px; color: var(--muted); margin-top: 2px; }
  button.ctrl {
    background: var(--surface);
    color: var(--fg);
    border: 1px solid var(--border);
    border-radius: 6px;
    padding: 5px 10px;
    font-size: 12px;
    font-family: var(--sans);
    cursor: pointer;
  }
  button.ctrl:hover { border-color: var(--muted); }
  button.ctrl.active { border-color: var(--accent); color: var(--accent); }

  .stats {
    display: grid;
    grid-template-columns: repeat(4, minmax(0, 1fr));
    gap: 10px;
  }
  @media (max-width: 780px) {
    .stats { grid-template-columns: repeat(2, minmax(0, 1fr)); }
  }
  .stat {
    background: var(--surface);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 12px 14px;
  }
  .stat-label { font-size: 11px; color: var(--muted); }
  .stat-val { font-size: 20px; font-weight: 650; font-family: var(--mono); margin-top: 2px; }
  .stat-sub { font-size: 11px; color: var(--muted); font-family: var(--mono); margin-top: 2px; }

  .panel {
    background: var(--surface);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 16px;
  }
  .panel-head {
    display: flex;
    justify-content: space-between;
    align-items: baseline;
    flex-wrap: wrap;
    gap: 8px;
    margin-bottom: 10px;
  }
  .panel-title { font-size: 14px; font-weight: 600; }
  .panel-sub { font-size: 11.5px; color: var(--muted); }

  .legend {
    display: flex;
    align-items: center;
    gap: 10px;
    flex-wrap: wrap;
    font-size: 11px;
    color: var(--muted);
  }
  .leg-item { display: inline-flex; align-items: center; gap: 4px; }
  .sw { width: 10px; height: 10px; border-radius: 2px; display: inline-block; }

  .toolbar {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    gap: 8px;
    margin-bottom: 10px;
  }
  .search {
    background: var(--surface-2);
    color: var(--fg);
    border: 1px solid var(--border);
    border-radius: 6px;
    padding: 5px 10px;
    font-size: 12px;
    font-family: var(--mono);
    min-width: 240px;
    flex: 1 1 240px;
    max-width: 380px;
    outline: none;
  }
  .search:focus { border-color: var(--accent); }
  .pill-group { display: flex; gap: 4px; flex-wrap: wrap; }
  .search-count { font-size: 11.5px; color: var(--muted); font-family: var(--mono); }

  .canvas-box {
    background: var(--surface-2);
    border: 1px solid var(--border);
    border-radius: 6px;
    padding: 10px;
    max-height: 62vh;
    overflow: auto;
  }
  canvas#fnCanvas { display: block; cursor: crosshair; }

  .inspector {
    margin-top: 10px;
    padding: 8px 12px;
    border-radius: 6px;
    background: var(--surface-2);
    border: 1px solid var(--border);
    font-family: var(--mono);
    font-size: 12px;
    min-height: 36px;
    display: flex;
    align-items: center;
    justify-content: space-between;
    flex-wrap: wrap;
    gap: 8px;
  }
  .inspector-muted { color: var(--muted); }
  .inspector-right { display: flex; gap: 12px; color: var(--muted); align-items: center; flex-wrap: wrap; }
  .inspector-right strong { color: var(--fg); }

  .badge {
    display: inline-block;
    padding: 1px 6px;
    border-radius: 999px;
    font-size: 10.5px;
    font-weight: 600;
    font-family: var(--mono);
    color: #fff;
  }

  .fn-table-wrap {
    margin-top: 10px;
    max-height: 380px;
    overflow: auto;
    border: 1px solid var(--border);
    border-radius: 6px;
  }
  table.fn-table {
    width: 100%;
    border-collapse: collapse;
    font-family: var(--mono);
    font-size: 12px;
  }
  table.fn-table th {
    position: sticky;
    top: 0;
    background: var(--surface);
    color: var(--muted);
    text-align: left;
    font-weight: 600;
    padding: 7px 10px;
    border-bottom: 1px solid var(--border);
  }
  table.fn-table td {
    padding: 6px 10px;
    border-bottom: 1px solid var(--border);
  }
  table.fn-table tr:hover td { background: var(--surface-2); cursor: pointer; }
  table.fn-table th.num, table.fn-table td.num { text-align: right; }
</style>
</head>
<body>
<div class="page">
  <header>
    <div>
      <h1>Run Like Hell (PS2, SLUS-20037) — Function Progress Map</h1>
      <div class="subtitle" id="subtitle"></div>
    </div>
    <div>
      <button class="ctrl" id="themeBtn" type="button">Toggle Light/Dark</button>
    </div>
  </header>

  <div class="stats" id="stats"></div>

  <div class="panel">
    <div class="panel-head">
      <div>
        <div class="panel-title">All Game Functions (<span id="totalFnCount"></span> Squares)</div>
        <div class="panel-sub">Every square is 1 function in binary address order (0x100008–0x1EB747). Hover to inspect, click to pin.</div>
      </div>
      <div class="legend">
        <span class="leg-item"><span class="sw" style="background:var(--st-match)"></span>Plain Match</span>
        <span class="leg-item"><span class="sw" style="background:var(--st-forced)"></span>Forced Match</span>
        <span class="leg-item"><span class="sw" style="background:var(--st-rep-all)"></span>Replays 100%</span>
        <span class="leg-item"><span class="sw" style="background:var(--st-rep-part)"></span>Replays Part</span>
        <span class="leg-item"><span class="sw" style="background:var(--st-unchecked)"></span>Unchecked</span>
        <span class="leg-item"><span class="sw" style="background:var(--st-inside)"></span>Inside / Non-C</span>
      </div>
    </div>

    <div class="toolbar">
      <input class="search" id="searchInput" type="search" placeholder="Filter by name, address, file, or part (gameplay, engine)...">
      <div class="pill-group" id="filterPills">
        <button class="ctrl active" data-filter="all" type="button">All</button>
        <button class="ctrl" data-filter="match" type="button">Plain Match</button>
        <button class="ctrl" data-filter="forced" type="button">Forced</button>
        <button class="ctrl" data-filter="replays" type="button">Replays</button>
        <button class="ctrl" data-filter="unchecked" type="button">Unchecked</button>
        <button class="ctrl" data-filter="near" type="button">Near (&le;20w)</button>
        <button class="ctrl" data-filter="cited" type="button">Port-Cited</button>
      </div>
      <div class="pill-group" id="sizePills" title="Square size">
        <button class="ctrl" data-size="6" type="button">S</button>
        <button class="ctrl active" data-size="10" type="button">M</button>
        <button class="ctrl" data-size="14" type="button">L</button>
        <button class="ctrl" data-size="18" type="button">XL</button>
      </div>
      <span class="search-count" id="matchCount"></span>
    </div>

    <div class="canvas-box">
      <canvas id="fnCanvas"></canvas>
    </div>
    <div class="inspector" id="canvasInspector">
      <span class="inspector-muted">Hover over any square to inspect function name, address, size, state, and replay coverage.</span>
    </div>
  </div>

  <div class="panel">
    <div class="panel-head">
      <div>
        <div class="panel-title">Remaining Non-Plain-Match Functions (<span id="workCount"></span>)</div>
        <div class="panel-sub">Click any row to highlight and jump to its square in the heatmap above. Sorted by closest word diff first.</div>
      </div>
    </div>
    <div class="fn-table-wrap">
      <table class="fn-table">
        <thead>
          <tr>
            <th>Function</th>
            <th>State</th>
            <th>Address</th>
            <th class="num">Words Off</th>
            <th class="num">Size</th>
            <th class="num">Replay Cov.</th>
            <th>Part</th>
            <th>Cited</th>
          </tr>
        </thead>
        <tbody id="workTable"></tbody>
      </table>
    </div>
  </div>
</div>

<script>
const DATA = __DATA_JSON__;

const STATE_NAMES = ["match", "match-forced", "replays-all", "replays-part", "unchecked", "inside", "missing"];
const STATE_LABELS = ["PLAIN MATCH", "FORCED MATCH", "REPLAYS 100%", "REPLAYS PART", "UNCHECKED", "INSIDE", "MISSING"];
const STATE_VARS = ["--st-match", "--st-forced", "--st-rep-all", "--st-rep-part", "--st-unchecked", "--st-inside", "--st-missing"];

function esc(s) {
  return String(s).replace(/[&<>"']/g, (c) => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
}
function hex(n) { return "0x" + n.toString(16).toUpperCase(); }
function pct(a, b) { return b ? (100 * a / b).toFixed(1) + "%" : "0.0%"; }
function kb(b) { return (b / 1024).toFixed(1) + " KB"; }

// Header & stats
document.getElementById("subtitle").textContent = `Generated ${DATA.generated} from build/status.tsv (SLUS-20037 game code)`;
document.getElementById("totalFnCount").textContent = DATA.total_fns.toLocaleString();

const c = DATA.counts;
const bb = DATA.bytes_by;
const provenFns = (c["match"] || 0) + (c["match-forced"] || 0) + (c["replays-all"] || 0);
const provenBytes = (bb["match"] || 0) + (bb["match-forced"] || 0) + (bb["replays-all"] || 0);
const openFns = (c["unchecked"] || 0) + (c["replays-part"] || 0) + (c["missing"] || 0);
const openBytes = (bb["unchecked"] || 0) + (bb["replays-part"] || 0) + (bb["missing"] || 0);

document.getElementById("stats").innerHTML = [
  ["Plain-C Byte Match", `${(c["match"] || 0).toLocaleString()} / ${DATA.total_fns.toLocaleString()}`, `${pct(c["match"] || 0, DATA.total_fns)} fns · ${pct(bb["match"] || 0, DATA.total_bytes)} code (${kb(bb["match"] || 0)})`],
  ["Proven on Every Path", `${provenFns.toLocaleString()} / ${DATA.total_fns.toLocaleString()}`, `${pct(provenFns, DATA.total_fns)} fns · ${pct(provenBytes, DATA.total_bytes)} code (${kb(provenBytes)})`],
  ["Remaining Unproven", `${openFns.toLocaleString()} fns`, `${c["unchecked"] || 0} unchecked · ${c["replays-part"] || 0} replays-part (${kb(openBytes)})`],
  ["Forced Matches", `${c["match-forced"] || 0} fns`, `${kb(bb["match-forced"] || 0)} · plain-C cleanup pass later`],
].map(([l, v, s]) => `<div class="stat"><div class="stat-label">${l}</div><div class="stat-val">${v}</div><div class="stat-sub">${s}</div></div>`).join("");

// Theme
let palette = null;
function refreshPalette() {
  const cs = getComputedStyle(document.documentElement);
  palette = {
    states: STATE_VARS.map((v) => cs.getPropertyValue(v).trim()),
    fg: cs.getPropertyValue("--fg").trim(),
    accent: cs.getPropertyValue("--accent").trim(),
  };
}
document.getElementById("themeBtn").addEventListener("click", () => {
  const cur = document.documentElement.getAttribute("data-theme") || "dark";
  document.documentElement.setAttribute("data-theme", cur === "dark" ? "light" : "dark");
  refreshPalette();
  renderBaseCanvas();
  presentCanvas();
});

// Canvas heatmap
const canvas = document.getElementById("fnCanvas");
const ctx = canvas.getContext("2d");
const baseCanvas = document.createElement("canvas");
const baseCtx = baseCanvas.getContext("2d");
const inspEl = document.getElementById("canvasInspector");
const searchInput = document.getElementById("searchInput");
const matchCountEl = document.getElementById("matchCount");

let activeFilter = "all";
let queryText = "";
let hoverIdx = -1;
let pinnedIdx = -1;
let selectedCellSize = 10;
try {
  const saved = parseInt(localStorage.getItem("rlh_progress_cell_size") || "", 10);
  if ([6, 10, 14, 18].includes(saved)) selectedCellSize = saved;
} catch (_) {}
let cellSize = selectedCellSize;
let cellGap = 2;
let cols = 100;
let rows = 30;
let canvasDpr = 1;
let filteredMask = null;

function recomputeFilter() {
  const q = queryText.trim().toLowerCase();
  const fns = DATA.fns;
  if (activeFilter === "all" && !q) {
    filteredMask = null;
    matchCountEl.textContent = "";
    return;
  }
  filteredMask = new Uint8Array(fns.length);
  let hits = 0;
  for (let i = 0; i < fns.length; i++) {
    const f = fns[i];
    const st = f[3];
    const wd = f[5];
    const cited = f[10];
    if (activeFilter === "match" && st !== 0) continue;
    if (activeFilter === "forced" && st !== 1) continue;
    if (activeFilter === "replays" && st !== 2 && st !== 3) continue;
    if (activeFilter === "unchecked" && st !== 4) continue;
    if (activeFilter === "near" && (st === 0 || st === 1 || wd < 0 || wd > 20)) continue;
    if (activeFilter === "cited" && !cited) continue;
    if (q) {
      const addrHex = f[0].toString(16);
      if (
        !f[1].toLowerCase().includes(q) &&
        !f[4].toLowerCase().includes(q) &&
        !f[11].toLowerCase().includes(q) &&
        !addrHex.includes(q.replace(/^0x/, ""))
      ) {
        continue;
      }
    }
    filteredMask[i] = 1;
    hits++;
  }
  matchCountEl.textContent = `${hits.toLocaleString()} matching`;
}

function layoutCanvas() {
  const box = canvas.parentElement;
  const avail = Math.max(320, box.clientWidth - 22);
  cellSize = selectedCellSize;
  cellGap = cellSize >= 8 ? 2 : 1;
  const step = cellSize + cellGap;
  cols = Math.max(16, Math.floor((avail + cellGap) / step));
  rows = Math.ceil(DATA.fns.length / cols);
  const w = cols * step - cellGap;
  const h = rows * step - cellGap;
  canvasDpr = Math.min(window.devicePixelRatio || 1, 2);
  if (h * canvasDpr > 15000) canvasDpr = 1;
  canvas.style.width = w + "px";
  canvas.style.height = h + "px";
  canvas.width = Math.round(w * canvasDpr);
  canvas.height = Math.round(h * canvasDpr);
  baseCanvas.width = canvas.width;
  baseCanvas.height = canvas.height;
  ctx.setTransform(canvasDpr, 0, 0, canvasDpr, 0, 0);
  baseCtx.setTransform(canvasDpr, 0, 0, canvasDpr, 0, 0);
}

function renderBaseCanvas() {
  if (!palette) refreshPalette();
  const step = cellSize + cellGap;
  const w = cols * step - cellGap;
  const h = rows * step - cellGap;
  baseCtx.clearRect(0, 0, w, h);
  const fns = DATA.fns;
  const mask = filteredMask;
  for (let i = 0; i < fns.length; i++) {
    const f = fns[i];
    const x = (i % cols) * step;
    const y = Math.floor(i / cols) * step;
    const dimmed = mask && !mask[i];
    baseCtx.globalAlpha = dimmed ? 0.14 : 1.0;
    baseCtx.fillStyle = palette.states[f[3]] || palette.states[6];
    baseCtx.fillRect(x, y, cellSize, cellSize);
  }
  baseCtx.globalAlpha = 1.0;
}

function drawHighlight(idx, color) {
  if (idx < 0) return;
  const step = cellSize + cellGap;
  const x = (idx % cols) * step;
  const y = Math.floor(idx / cols) * step;
  ctx.strokeStyle = color;
  ctx.lineWidth = 2;
  ctx.strokeRect(x - 1, y - 1, cellSize + 2, cellSize + 2);
}

function presentCanvas() {
  ctx.setTransform(1, 0, 0, 1, 0, 0);
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  ctx.drawImage(baseCanvas, 0, 0);
  ctx.setTransform(canvasDpr, 0, 0, canvasDpr, 0, 0);
  if (pinnedIdx >= 0) drawHighlight(pinnedIdx, palette.accent);
  if (hoverIdx >= 0) drawHighlight(hoverIdx, palette.fg);
}

function indexAtEvent(ev) {
  const rect = canvas.getBoundingClientRect();
  const x = ev.clientX - rect.left;
  const y = ev.clientY - rect.top;
  const step = cellSize + cellGap;
  const col = Math.floor(x / step);
  const row = Math.floor(y / step);
  if (col < 0 || col >= cols || row < 0 || row >= rows) return -1;
  const idx = row * cols + col;
  return idx < DATA.fns.length ? idx : -1;
}

function formatInspector(idx) {
  const f = DATA.fns[idx];
  const stColor = palette.states[f[3]];
  const wdText = f[5] >= 0 ? `${f[5]}w off` : "";
  const covText = f[6] ? `replays ${f[7]}/${f[6]} ins (${f[9]}/${f[8]} br)` : "";
  const citedText = f[10] ? "port-cited" : "";
  inspEl.innerHTML =
    `<span><strong>${esc(f[1])}</strong> ${f[4] ? `<span class="inspector-muted">(${esc(f[4])})</span>` : ""}</span>` +
    `<span class="inspector-right">` +
    `<span>${hex(f[0])}</span>` +
    `<span>${f[2].toLocaleString()} B</span>` +
    (wdText ? `<strong>${wdText}</strong>` : "") +
    (covText ? `<span>${covText}</span>` : "") +
    (f[11] ? `<span>${esc(f[11])}</span>` : "") +
    (citedText ? `<span>${citedText}</span>` : "") +
    `<span class="badge" style="background:${stColor}">${STATE_LABELS[f[3]]}</span>` +
    `</span>`;
}

canvas.addEventListener("mousemove", (ev) => {
  const idx = indexAtEvent(ev);
  if (idx !== hoverIdx) {
    hoverIdx = idx;
    presentCanvas();
    if (idx >= 0) formatInspector(idx);
    else if (pinnedIdx >= 0) formatInspector(pinnedIdx);
  }
});
canvas.addEventListener("mouseleave", () => {
  if (hoverIdx !== -1) {
    hoverIdx = -1;
    presentCanvas();
    if (pinnedIdx >= 0) formatInspector(pinnedIdx);
  }
});
canvas.addEventListener("click", (ev) => {
  const idx = indexAtEvent(ev);
  if (idx >= 0) {
    pinnedIdx = idx;
    formatInspector(idx);
    presentCanvas();
  }
});

document.querySelectorAll("#filterPills button").forEach((btn) => {
  btn.addEventListener("click", () => {
    document.querySelectorAll("#filterPills button").forEach((b) => b.classList.remove("active"));
    btn.classList.add("active");
    activeFilter = btn.dataset.filter;
    recomputeFilter();
    renderBaseCanvas();
    presentCanvas();
  });
});

document.querySelectorAll("#sizePills button").forEach((btn) => {
  const sz = parseInt(btn.dataset.size, 10);
  btn.classList.toggle("active", sz === selectedCellSize);
  btn.addEventListener("click", () => {
    document.querySelectorAll("#sizePills button").forEach((b) => b.classList.remove("active"));
    btn.classList.add("active");
    selectedCellSize = sz;
    try { localStorage.setItem("rlh_progress_cell_size", String(sz)); } catch (_) {}
    relayoutCanvas(true);
  });
});

let searchTimer = null;
searchInput.addEventListener("input", () => {
  clearTimeout(searchTimer);
  searchTimer = setTimeout(() => {
    queryText = searchInput.value;
    recomputeFilter();
    renderBaseCanvas();
    presentCanvas();
  }, 80);
});

// Remaining work table (everything except plain match and inside)
const workRows = DATA.fns
  .map((f, idx) => ({ f, idx }))
  .filter(({ f }) => f[3] !== 0 && f[3] !== 5)
  .sort((a, b) => {
    const wa = a.f[5] >= 0 ? a.f[5] : 1e9;
    const wb = b.f[5] >= 0 ? b.f[5] : 1e9;
    if (wa !== wb) return wa - wb;
    return b.f[2] - a.f[2];
  });
document.getElementById("workCount").textContent = workRows.length.toLocaleString();
const workTbody = document.getElementById("workTable");
refreshPalette();
workRows.forEach(({ f, idx }) => {
  const tr = document.createElement("tr");
  const stColor = palette.states[f[3]];
  const cov = f[6] ? `${f[7]}/${f[6]}` : "-";
  tr.innerHTML =
    `<td>${esc(f[1])}</td>` +
    `<td><span class="badge" style="background:${stColor}">${STATE_LABELS[f[3]]}</span></td>` +
    `<td>${hex(f[0])}</td>` +
    `<td class="num">${f[5] >= 0 ? f[5] : "-"}</td>` +
    `<td class="num">${f[2].toLocaleString()} B</td>` +
    `<td class="num">${cov}</td>` +
    `<td>${esc(f[11])}</td>` +
    `<td>${f[10] ? "yes" : ""}</td>`;
  tr.addEventListener("click", () => {
    pinnedIdx = idx;
    formatInspector(idx);
    presentCanvas();
    const box = canvas.parentElement;
    const step = cellSize + cellGap;
    const y = Math.floor(idx / cols) * step;
    box.scrollTo({ top: Math.max(0, y - box.clientHeight / 2), behavior: "smooth" });
    box.scrollIntoView({ behavior: "smooth", block: "nearest" });
  });
  workTbody.appendChild(tr);
});

let lastCanvasAvail = 0;
function relayoutCanvas(force) {
  const avail = Math.max(320, canvas.parentElement.clientWidth - 22);
  if (!force && avail === lastCanvasAvail) return;
  lastCanvasAvail = avail;
  layoutCanvas();
  renderBaseCanvas();
  presentCanvas();
}

relayoutCanvas(true);
window.addEventListener("resize", () => relayoutCanvas(false));
if (typeof ResizeObserver !== "undefined") {
  new ResizeObserver(() => relayoutCanvas(false)).observe(canvas.parentElement);
}
requestAnimationFrame(() => relayoutCanvas(false));
</script>
</body>
</html>
"""


def generate(tsv_path: Path = DEFAULT_TSV, out_path: Path = DEFAULT_OUT) -> dict:
    payload = build_payload(tsv_path)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    html = HTML_TEMPLATE.replace("__DATA_JSON__", json.dumps(payload, separators=(",", ":")))
    out_path.write_text(html, encoding="utf-8")
    return payload


def main(argv=None):
    p = argparse.ArgumentParser(description="Generate an offline HTML function progress heatmap for RLH.")
    p.add_argument("status_tsv", nargs="?", type=Path, default=DEFAULT_TSV, help="Path to build/status.tsv")
    p.add_argument("-o", "--output", type=Path, default=DEFAULT_OUT, help="Output HTML file path")
    args = p.parse_args(argv)
    if not args.status_tsv.is_file():
        print(f"error: status TSV not found: {args.status_tsv}", file=sys.stderr)
        return 1
    payload = generate(args.status_tsv, args.output)
    print(f"Wrote {args.output} ({payload['total_fns']} functions)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
