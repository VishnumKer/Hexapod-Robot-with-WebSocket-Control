#pragma once

// ============================================================
//  webpage.h — Embedded HTML for the game-controller UI
//  (Mirroring the R4 v2 premium interface)
// ============================================================

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Hexapod Controller</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Outfit:wght@300;400;600;700&display=swap" rel="stylesheet">
<style>
  *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }
  :root {
    --bg:        #0d0f14;
    --surface:   #171a22;
    --card:      #1e2130;
    --border:    #2a2f42;
    --accent:    #4f8aff;
    --green:     #22c55e;
    --yellow:    #f59e0b;
    --red:       #ef4444;
    --purple:    #a78bfa;
    --text:      #e2e8f0;
    --muted:     #64748b;
    --glow-blue: 0 0 18px rgba(79,138,255,.55);
    --glow-grn:  0 0 18px rgba(34,197,94,.55);
    --glow-yel:  0 0 18px rgba(245,158,11,.45);
    --glow-red:  0 0 18px rgba(239,68,68,.55);
    --glow-pur:  0 0 18px rgba(167,139,250,.45);
  }
  body {
    background: var(--bg);
    font-family: 'Outfit', sans-serif;
    color: var(--text);
    min-height: 100vh;
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 16px 12px 32px;
    background-image: radial-gradient(ellipse 80% 50% at 50% -10%, rgba(79,138,255,.12) 0%, transparent 70%);
  }
  .hdr {
    width: 100%; max-width: 480px;
    display: flex; align-items: center; justify-content: space-between;
    padding: 10px 16px;
    background: var(--surface);
    border: 1px solid var(--border);
    border-radius: 16px;
    margin-bottom: 20px;
  }
  .hdr-title { font-size: 1.1rem; font-weight: 700; letter-spacing: .5px; }
  .hdr-title span { color: var(--accent); }
  .status-dot {
    width: 10px; height: 10px; border-radius: 50%;
    background: var(--red);
    box-shadow: 0 0 8px var(--red);
    transition: background .4s, box-shadow .4s;
  }
  .status-dot.live { background: var(--green); box-shadow: 0 0 8px var(--green); }
  .status-label { font-size: .75rem; color: var(--muted); margin-right: 8px; }
  .section-label {
    font-size: .65rem; font-weight: 600; letter-spacing: 1.5px;
    color: var(--muted); text-transform: uppercase;
    margin-bottom: 10px; text-align: center;
  }
  .card {
    width: 100%; max-width: 480px;
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 20px;
    padding: 20px 18px;
    margin-bottom: 14px;
  }
  .dpad-wrap {
    display: grid; grid-template-columns: 1fr 1fr 1fr; grid-template-rows: 1fr 1fr 1fr;
    gap: 8px; width: 216px; margin: 0 auto;
  }
  .dpad-btn {
    width: 64px; height: 64px;
    border: none; border-radius: 14px;
    font-size: .75rem; font-weight: 600; font-family: 'Outfit', sans-serif;
    cursor: pointer; display: flex; flex-direction: column; align-items: center; justify-content: center;
    gap: 4px; transition: transform .1s, box-shadow .15s, background .15s;
    user-select: none; -webkit-tap-highlight-color: transparent;
  }
  .dpad-btn svg { width: 22px; height: 22px; }
  .dpad-btn:active, .dpad-btn.pressed { transform: scale(.92); }
  .dpad-fwd  { background: #153a22; color: var(--green); border: 1px solid #1e5c34; }
  .dpad-fwd:active  { box-shadow: var(--glow-grn); }
  .dpad-bwd  { background: #153a22; color: var(--green); border: 1px solid #1e5c34; }
  .dpad-bwd:active  { box-shadow: var(--glow-grn); }
  .dpad-lft  { background: #153a22; color: var(--green); border: 1px solid #1e5c34; }
  .dpad-lft:active  { box-shadow: var(--glow-grn); }
  .dpad-rgt  { background: #153a22; color: var(--green); border: 1px solid #1e5c34; }
  .dpad-rgt:active  { box-shadow: var(--glow-grn); }
  .dpad-stop { background: #3b1212; color: var(--red); border: 1px solid #6b2020; font-size: .7rem; }
  .dpad-stop:active { box-shadow: var(--glow-red); }
  .dpad-empty { background: transparent; border: none; cursor: default; }
  .action-grid, .body-grid { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 9px; }
  .act-btn {
    border: none; border-radius: 14px; padding: 14px 6px;
    font-family: 'Outfit', sans-serif; font-size: .72rem; font-weight: 600;
    cursor: pointer; text-align: center; line-height: 1.3;
    transition: transform .1s, box-shadow .15s;
    user-select: none; -webkit-tap-highlight-color: transparent;
  }
  .act-btn:active { transform: scale(.92); }
  .btn-blue   { background: #0f2040; color: var(--accent);  border: 1px solid #1e3d6e; }
  .btn-blue:active   { box-shadow: var(--glow-blue); }
  .btn-yellow { background: #2e2006; color: var(--yellow); border: 1px solid #5a3f0a; }
  .btn-yellow:active { box-shadow: var(--glow-yel); }
  .btn-purple { background: #1e1535; color: var(--purple); border: 1px solid #3a2468; }
  .btn-purple:active { box-shadow: var(--glow-pur); }
  .speed-row { display: flex; align-items: center; justify-content: center; gap: 14px; }
  .speed-label { font-size: .8rem; font-weight: 600; color: var(--muted); }
  .speed-label.active-walk { color: var(--yellow); }
  .speed-label.active-run  { color: var(--accent); }
  .toggle-track {
    width: 60px; height: 30px; border-radius: 15px; background: var(--border);
    position: relative; cursor: pointer; border: 1px solid #3a3f55; transition: background .3s;
  }
  .toggle-track.fast { background: #1e3d6e; }
  .toggle-thumb {
    width: 24px; height: 24px; border-radius: 12px; background: var(--yellow);
    position: absolute; top: 2px; left: 2px; transition: transform .3s, background .3s;
    box-shadow: 0 2px 6px rgba(0,0,0,.4);
  }
  .toggle-track.fast .toggle-thumb { transform: translateX(30px); background: var(--accent); }
</style>
</head>
<body>
<div class="hdr">
  <div class="hdr-title">Hex<span>apod</span> ESP32</div>
  <div style="display:flex;align-items:center;gap:8px">
    <span class="status-label" id="statusTxt">Offline</span>
    <div class="status-dot" id="statusDot"></div>
  </div>
</div>
<div class="card">
  <div class="section-label">Movement</div>
  <div class="dpad-wrap">
    <div class="dpad-empty"></div>
    <button id="w 1 1" class="dpad-btn dpad-fwd" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="18 15 12 9 6 15"/></svg>FWD
    </button>
    <div class="dpad-empty"></div>
    <button id="w 3 1" class="dpad-btn dpad-lft" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="15 18 9 12 15 6"/></svg>LEFT
    </button>
    <button id="w 0 1" class="dpad-btn dpad-stop" onclick="send(this)">&#9632;<br>STOP</button>
    <button id="w 4 1" class="dpad-btn dpad-rgt" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="9 18 15 12 9 6"/></svg>RIGHT
    </button>
    <div class="dpad-empty"></div>
    <button id="w 2 1" class="dpad-btn dpad-bwd" onclick="send(this)">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="6 9 12 15 18 9"/></svg>BWD
    </button>
    <div class="dpad-empty"></div>
  </div>
</div>
<div class="card">
  <div class="section-label">Actions</div>
  <div class="action-grid">
    <button id="w 5 3"  class="act-btn btn-yellow" onclick="send(this)">🤝 Shake</button>
    <button id="w 6 3"  class="act-btn btn-yellow" onclick="send(this)">👋 Wave</button>
    <button id="w 15"   class="act-btn btn-yellow" onclick="send(this)">🔄 Reset</button>
    <button id="w 12"   class="act-btn btn-yellow" onclick="send(this)">🔧 Service</button>
    <button id="w 8 5"  class="act-btn btn-blue"   onclick="send(this)">⬆ Head Up</button>
    <button id="w 9 5"  class="act-btn btn-blue"   onclick="send(this)">⬇ Head Dn</button>
  </div>
</div>
<div class="card">
  <div class="section-label">Body Adjust</div>
  <div class="body-grid">
    <button id="w 11 5" class="act-btn btn-blue"   onclick="send(this)">◀ Body L</button>
    <button id="w 13"   class="act-btn btn-blue"   onclick="send(this)">▲ Higher</button>
    <button id="w 10 5" class="act-btn btn-blue"   onclick="send(this)">Body R ▶</button>
    <button id="w 16"   class="act-btn btn-purple"  onclick="send(this)">↺ Twist L</button>
    <button id="w 14"   class="act-btn btn-blue"   onclick="send(this)">▼ Lower</button>
    <button id="w 17"   class="act-btn btn-purple"  onclick="send(this)">↻ Twist R</button>
  </div>
</div>
<div class="card">
  <div class="section-label">Speed</div>
  <div class="speed-row">
    <span class="speed-label active-walk" id="lblWalk">🐢 Walk</span>
    <div class="toggle-track" id="speedToggle" onclick="toggleSpeed()">
      <div class="toggle-thumb" id="speedThumb"></div>
    </div>
    <span class="speed-label" id="lblRun">⚡ Run</span>
  </div>
</div>
<script>
var ws;
var isFast = false;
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
function toggleSpeed() {
  isFast = !isFast;
  var track = document.getElementById('speedToggle');
  var lblW  = document.getElementById('lblWalk');
  var lblR  = document.getElementById('lblRun');
  if (isFast) {
    track.classList.add('fast');
    lblW.classList.remove('active-walk');
    lblR.classList.add('active-run');
    if (ws && ws.readyState === WebSocket.OPEN) ws.send('w 7 1');
  } else {
    track.classList.remove('fast');
    lblR.classList.remove('active-run');
    lblW.classList.add('active-walk');
    if (ws && ws.readyState === WebSocket.OPEN) ws.send('w 0 0');
  }
}
window.onload = start;
</script>
</body>
</html>
)rawliteral";
