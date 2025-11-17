import React, { useMemo, useState } from "react";
import { motion, AnimatePresence } from "framer-motion";
import { Play, Pause, Sliders, Wand2, Sparkles, LayoutPanelLeft, Atom, Circle, Waves, Piano } from "lucide-react";

// --- minimal token CSS (mirrors your TokenPack) ---
const Tokens = () => (
  <style>{`
    :root[data-theme="echo-dark"]{
      --color-primary:#FF6A1A; --color-secondary:#B100FF; --color-accent:#C845F5;
      --bg:#0B061A; --panelA:#2D0B42; --panelB:#19072E;
      --text:#F5F5F5; --muted:#A6A3B0; --border:#FFFFFF0D; --border-strong:#FFFFFF29;
      --r-md:12px; --r-lg:16px; --g:16px; --dur:150ms; --easing:cubic-bezier(0.2,0,0.2,1);
      font-family: Inter, Roboto, system-ui, -apple-system, 'Segoe UI', Arial, sans-serif;
    }
    html,body,#root{background:var(--bg); color:var(--text)}
    .eg-panel{background:linear-gradient(180deg,var(--panelA),var(--panelB)); border:1px solid var(--border); border-radius:var(--r-lg);}
    .eg-btn{background:linear-gradient(135deg,var(--color-primary),var(--color-secondary)); border:1px solid var(--border-strong); border-radius:var(--r-md); color:var(--text); padding:10px 14px; transition:transform var(--dur) var(--easing)}
    .eg-btn:active{transform:translateY(1px)}
    .eg-chip{border:1px solid var(--border-strong); padding:6px 10px; border-radius:999px; color:var(--text); opacity:.9}
    .eg-grid{display:grid; gap:var(--g)}
    .eg-title{letter-spacing:.3px; font-weight:700}
    .eg-sub{color:var(--muted); font-size:12px}
    .bar{height:6px; border-radius:999px; background:#ffffff1a; overflow:hidden}
    .bar>i{display:block; height:100%; background:linear-gradient(90deg,var(--color-secondary),var(--color-accent)); width:60%}
    .kbd{font-family: ui-monospace, SFMono-Regular, Menlo, monospace; font-size:12px; border:1px solid var(--border-strong); border-radius:6px; padding:2px 6px; color:var(--muted)}
  `}</style>
);

// Simple control stub
const Knob = ({ label, value=0.5 }) => (
  <div className="eg-panel p-3 flex items-center gap-3">
    <div className="w-10 h-10 rounded-full" style={{background:"radial-gradient( circle at 30% 30%, #ffffff22, #0000)", boxShadow:"0 0 24px #B100FF55"}} />
    <div className="flex-1">
      <div className="text-sm">{label}</div>
      <div className="bar mt-1"><i style={{width:`${Math.round(value*100)}%`}}></i></div>
    </div>
  </div>
);

// --- Layout 1: Dockable Studio Panels ---
const DockablePanels = () => {
  const chips = ["Ionian C", "Dorian D", "Aeolian A", "Melodic Minor", "Lydian" ];
  const suggestions = ["I – vi – IV – V", "ii – V – I", "i – bVII – bVI", "I – IV – bVII", "iii – vi – IV – V"]; 
  return (
    <div className="eg-grid" style={{gridTemplateColumns:"280px 1fr 320px"}}>
      {/* Left: Scale & Chords */}
      <section className="eg-panel p-4">
        <div className="flex items-center gap-2 eg-title"><LayoutPanelLeft size={16}/> Scale & Chords</div>
        <div className="eg-sub mt-1">Browse keys, modes, and family chords</div>
        <div className="flex flex-wrap gap-2 mt-4">
          {chips.map((c,i)=> <span key={i} className="eg-chip">{c}</span>)}
        </div>
        <div className="mt-4 grid grid-cols-3 gap-2 text-center">
          {"C Dm Em F G Am Bdim".split(" ").map((ch,i)=> (
            <button key={i} className="eg-panel p-2" style={{borderColor:"#FFFFFF29"}}>{ch}</button>
          ))}
        </div>
      </section>

      {/* Center: Progression timeline */}
      <section className="eg-panel p-4">
        <div className="flex items-center justify-between">
          <div className="eg-title flex items-center gap-2"><Piano size={16}/> Progression</div>
          <div className="flex items-center gap-2"><span className="kbd">Space</span><span className="eg-sub">Play/Stop</span></div>
        </div>
        <div className="mt-4 h-40 eg-panel p-2 flex gap-2 items-end">
          {"Cmaj7 Am7 Dm7 G7".split(" ").map((c,i)=> (
            <div key={i} className="flex-1 eg-panel p-2 text-center" style={{minWidth:60}}>
              <div className="text-sm">{c}</div>
              <div className="bar mt-2"><i style={{width:[70,40,55,80][i]+"%"}}/></div>
            </div>
          ))}
        </div>
        <div className="mt-4 grid grid-cols-3 gap-3">
          <Knob label="Swing" value={0.34}/>
          <Knob label="Humanize" value={0.42}/>
          <Knob label="Strum Width" value={0.22}/>
        </div>
      </section>

      {/* Right: AI Suggestions */}
      <section className="eg-panel p-4">
        <div className="eg-title flex items-center gap-2"><Sparkles size={16}/> AI Suggestions</div>
        <div className="eg-sub mt-1">Genre: Deep/Tech House</div>
        <div className="mt-3 grid gap-2">
          {suggestions.map((s,i)=> (
            <button key={i} className="eg-panel p-3 text-left hover:brightness-110 transition"><Wand2 size={14} className="inline mr-2"/>{s}</button>
          ))}
        </div>
        <button className="eg-btn w-full mt-4 flex items-center justify-center gap-2"><Play size={14}/> Generate Melody</button>
      </section>
    </div>
  );
};

// --- Layout 2: Harmonic Orbit (radial chord map) ---
const HarmonicOrbit = () => {
  const size = 460; const rOuter = 170; const rInner = 100; const center = size/2;
  const chords = useMemo(()=> {
    const names = ["C","Dm","Em","F","G","Am","Bdim","C7","Fmaj7","G7","Am9","Dsus4","Eø","A7","Bb","Gm"]; // demo
    return Array.from({length:names.length}).map((_,i)=>({name:names[i], angle:(i/names.length)*Math.PI*2}))
  },[]);

  return (
    <div className="eg-grid" style={{gridTemplateColumns:"360px 1fr"}}>
      {/* Left: Controls */}
      <section className="eg-panel p-4">
        <div className="eg-title flex items-center gap-2"><Atom size={16}/> Harmonic Orbit</div>
        <div className="eg-sub mt-1">Key: C Major · Mode: Ionian</div>
        <div className="mt-4 grid gap-3">
          <Knob label="Tension Bias" value={0.6}/>
          <Knob label="Brightness" value={0.45}/>
          <Knob label="Borrowed %" value={0.35}/>
        </div>
        <button className="eg-btn w-full mt-4 flex items-center justify-center gap-2"><Play size={14}/> Audition Orbit</button>
      </section>

      {/* Right: Orbit canvas */}
      <section className="eg-panel p-4 flex items-center justify-center">
        <svg width={size} height={size}>
          <defs>
            <radialGradient id="g" cx="50%" cy="50%" r="60%">
              <stop offset="0%" stopColor="#FFFFFF11"/>
              <stop offset="100%" stopColor="#00000000"/>
            </radialGradient>
          </defs>
          <circle cx={center} cy={center} r={rOuter+8} fill="url(#g)" stroke="#FFFFFF10"/>
          <circle cx={center} cy={center} r={rInner} fill="none" stroke="#FFFFFF18" strokeDasharray="6 6"/>
          {chords.map((c,i)=>{
            const x = center + Math.cos(c.angle - Math.PI/2)*rOuter;
            const y = center + Math.sin(c.angle - Math.PI/2)*rOuter;
            return (
              <g key={i}>
                <line x1={center} y1={center} x2={x} y2={y} stroke="#FFFFFF0D"/>
                <circle cx={x} cy={y} r={18} fill="#B100FF" opacity={0.85} stroke="#FFFFFF22"/>
                <text x={x} y={y+4} textAnchor="middle" fontSize="11" fill="#F5F5F5">{c.name}</text>
              </g>
            );
          })}
          <circle cx={center} cy={center} r={28} fill="#FF6A1A"/>
          <text x={center} y={center+4} textAnchor="middle" fontSize="12" fill="#0B061A" fontWeight={700}>C</text>
        </svg>
      </section>
    </div>
  );
};

// --- Shell with switcher ---
export default function EchoGrooveWireframes(){
  const [mode, setMode] = useState("dock");
  return (
    <div data-theme="echo-dark" className="p-5 eg-grid" style={{gridTemplateRows:"auto 1fr", height:"100%"}}>
      <Tokens/>
      <header className="flex items-center justify-between">
        <div className="flex items-center gap-3">
          <Waves/>
          <div>
            <div className="eg-title">EchoGroove – Interactive Wireframes</div>
            <div className="eg-sub">Choose a layout mode below</div>
          </div>
        </div>
        <div className="flex gap-2">
          <button className="eg-btn" onClick={()=>setMode("dock")}><LayoutPanelLeft size={16}/> Dockable Panels</button>
          <button className="eg-btn" onClick={()=>setMode("orbit")}><Circle size={16}/> Harmonic Orbit</button>
        </div>
      </header>

      <main className="mt-4">
        <AnimatePresence mode="wait">
          {mode==="dock" && (
            <motion.div key="dock" initial={{opacity:0, y:6}} animate={{opacity:1, y:0}} exit={{opacity:0, y:-6}} transition={{duration:.2}}>
              <DockablePanels/>
            </motion.div>
          )}
          {mode==="orbit" && (
            <motion.div key="orbit" initial={{opacity:0, y:6}} animate={{opacity:1, y:0}} exit={{opacity:0, y:-6}} transition={{duration:.2}}>
              <HarmonicOrbit/>
            </motion.div>
          )}
        </AnimatePresence>
      </main>

      <footer className="mt-4 flex items-center justify-between eg-sub">
        <div className="flex items-center gap-2"><Sliders size={14}/> All visuals use your EchoGroove tokens.</div>
        <div>Tip: <span className="kbd">1</span> Dock · <span className="kbd">2</span> Orbit (implementable as keyboard shortcuts)</div>
      </footer>
    </div>
  );
}
