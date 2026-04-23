#pragma once

// ============================================================
//  webpage.h — Embedded HTML for the game-controller UI
//  Served over HTTP on port 80. Communicates with the Arduino
//  via WebSocket on port 81.
// ============================================================

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Hexapod Controller</title>
<meta name="description" content="Premium Black & Yellow wireless controller for Hexapod robot">
<style>
  *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }

  :root {
    --bg:        #000000;
    --surface:   #111111;
    --card:      #1a1a1a;
    --border:    #333333;
    --accent:    #ffcc00;
    --green:     #22c55e;
    --red:       #ef4444;
    --text:      #ffffff;
    --muted:     #888888;
    --glow-yel:  0 0 15px rgba(255,204,0,0.5);
  }

  body {
    background: var(--bg);
    font-family: 'Inter', -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
    color: var(--text);
    min-height: 100vh;
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 16px 12px 32px;
  }

  /* ---- Header ---- */
  .hdr {
    width: 100%; max-width: 480px;
    display: flex; align-items: center; justify-content: space-between;
    padding: 10px 16px;
    background: var(--surface);
    border: 1px solid var(--border);
    border-radius: 16px;
    margin-bottom: 20px;
  }
  .hdr-title { font-size: 1.1rem; font-weight: 700; letter-spacing: .5px; color: var(--text); }
  .hdr-title span { color: var(--accent); }
  .status-dot {
    width: 10px; height: 10px; border-radius: 50%;
    background: var(--red);
    box-shadow: 0 0 8px var(--red);
    transition: background .4s, box-shadow .4s;
  }
  .status-dot.live { background: var(--accent); box-shadow: 0 0 8px var(--accent); }
  .status-label { font-size: .75rem; color: var(--muted); margin-right: 8px; }

  /* ---- Section labels ---- */
  .section-label {
    font-size: .65rem; font-weight: 600; letter-spacing: 1.5px;
    color: var(--accent); text-transform: uppercase;
    margin-bottom: 10px; text-align: center;
  }

  /* ---- Card ---- */
  .card {
    width: 100%; max-width: 480px;
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 20px;
    padding: 20px 18px;
    margin-bottom: 14px;
  }

  /* ============ D-PAD ============ */
  .dpad-wrap {
    display: grid; grid-template-columns: 1fr 1fr 1fr; grid-template-rows: 1fr 1fr 1fr;
    gap: 8px; width: 216px; margin: 0 auto;
  }
  .dpad-btn {
    width: 64px; height: 64px;
    border: 1px solid var(--border); border-radius: 14px;
    background: #222; color: var(--text);
    font-size: .75rem; font-weight: 600;
    cursor: pointer; display: flex; flex-direction: column;
    align-items: center; justify-content: center;
    transition: transform .1s, box-shadow .15s, background .15s, border-color .15s;
    user-select: none;
  }
  .dpad-btn svg { width: 22px; height: 22px; stroke: var(--muted); transition: stroke .15s; }
  .dpad-btn:active, .dpad-btn.pressed { 
    transform: scale(.92); 
    background: #333; 
    border-color: var(--accent); 
    color: var(--accent);
    box-shadow: var(--glow-yel);
  }
  .dpad-btn:active svg, .dpad-btn.pressed svg { stroke: var(--accent); }
  .dpad-stop { color: var(--red); border-color: #400; }
  .dpad-stop:active { box-shadow: 0 0 15px rgba(239,68,68,0.4); border-color: var(--red); color: var(--red); }
  .dpad-empty { background: transparent; border: none; cursor: default; }

  /* ============ ACTION / BODY BUTTONS ============ */
  .action-grid, .body-grid {
    display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 9px;
  }
  .act-btn {
    border: 1px solid var(--border); border-radius: 14px; padding: 14px 6px;
    background: #222; color: var(--text);
    font-size: .72rem; font-weight: 600;
    cursor: pointer; text-align: center; line-height: 1.3;
    transition: transform .1s, box-shadow .15s, border-color .15s, color .15s;
    user-select: none;
  }
  .act-btn:active { transform: scale(.92); border-color: var(--accent); color: var(--accent); box-shadow: var(--glow-yel); }
</style>
</head>
<body>

<div class="hdr">
  <div class="hdr-title">Hex<span>apod</span> R4</div>
  <div style="display:flex;align-items:center;gap:8px">
    <span class="status-label" id="statusTxt">Offline</span>
    <div class="status-dot" id="statusDot"></div>
  </div>
</div>

<div class="card">
  <div class="section-label">Movement</div>
  <div class="dpad-wrap">
    <div class="dpad-empty"></div>
    <button id="w 1 1" class="dpad-btn" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke-width="2.5"><polyline points="18 15 12 9 6 15"/></svg>FWD
    </button>
    <div class="dpad-empty"></div>

    <button id="w 3 1" class="dpad-btn" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke-width="2.5"><polyline points="15 18 9 12 15 6"/></svg>LEFT
    </button>
    <button id="w 0 1" class="dpad-btn dpad-stop" onclick="send(this)">&#9632;<br>STOP</button>
    <button id="w 4 1" class="dpad-btn" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke-width="2.5"><polyline points="9 18 15 12 9 6"/></svg>RIGHT
    </button>

    <div class="dpad-empty"></div>
    <button id="w 2 1" class="dpad-btn" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke-width="2.5"><polyline points="6 9 12 15 18 9"/></svg>BWD
    </button>
    <div class="dpad-empty"></div>
  </div>
</div>

<div class="card">
  <div class="section-label">Actions</div>
  <div class="action-grid">
    <button id="w 5 3"  class="act-btn" onclick="send(this)">&#x1F91D; Shake</button>
    <button id="w 6 3"  class="act-btn" onclick="send(this)">&#x1F44B; Wave</button>
    <button id="w 15"   class="act-btn" onclick="send(this)">&#x1F504; Reset</button>
    <button id="w 8 5"  class="act-btn" onclick="send(this)">&#x2B06; Head Up</button>
    <button id="w 9 5"  class="act-btn" onclick="send(this)">&#x2B07; Head Dn</button>
  </div>
</div>

<div class="card">
  <div class="section-label">Body Adjust</div>
  <div class="body-grid">
    <button id="w 11 5" class="act-btn" onclick="send(this)">&#x25C4; Body L</button>
    <button id="w 13"   class="act-btn" onclick="send(this)">&#x25B2; Higher</button>
    <button id="w 10 5" class="act-btn" onclick="send(this)">Body R &#x25BA;</button>
    <button id="w 16"   class="act-btn" onclick="send(this)">&#x21BA; Twist L</button>
    <button id="w 14"   class="act-btn" onclick="send(this)">&#x25BC; Lower</button>
    <button id="w 17"   class="act-btn" onclick="send(this)">&#x21BB; Twist R</button>
  </div>
</div>

<script>
var ws;
function start() {
  ws = new WebSocket('ws://' + window.location.hostname + ':81/');
  ws.onopen  = function() { setStatus(true); };
  ws.onclose = function() { setStatus(false); setTimeout(start, 3000); };
  ws.onerror = function() { setStatus(false); };
  ws.onmessage = function(e) { console.log('rx:', e.data); };
}
function setStatus(live) {
  var dot = document.getElementById('statusDot');
  var txt = document.getElementById('statusTxt');
  if (live) { dot.classList.add('live'); txt.textContent = 'Live'; }
  else       { dot.classList.remove('live'); txt.textContent = 'Offline'; }
}
function send(el) {
  if (ws && ws.readyState === WebSocket.OPEN) {
    ws.send(el.id);
    el.classList.add('pressed');
    setTimeout(function(){ el.classList.remove('pressed'); }, 150);
  }
}
window.onload = start;
</script>
</body>
</html>
)rawliteral";
