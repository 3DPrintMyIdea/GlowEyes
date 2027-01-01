// Appli web (une seule page, servie par web.h). Français ou anglais selon la langue du téléphone.
// Même appli pour toutes les créatures : le nom et la créature se choisissent dans Réglages.
// Onglets Yeux, Nez (créatures qui en ont un), Horaires, Réglages avec une barre en bas, comme une appli de téléphone.
#pragma once
static constexpr char PAGE_WEB[] PROGMEM = R"=====(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0b0f1e"><title>…</title>
<link rel="icon" href="/icone.svg" type="image/svg+xml"><link rel="apple-touch-icon" href="/icone.png">
<meta name="apple-mobile-web-app-capable" content="yes"><meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="GlowEyes"><meta name="application-name" content="GlowEyes">
<style>
:root{color-scheme:dark;--bg:#0b0f1e;--bg2:#1d1944;--card:rgba(255,255,255,.055);--card2:rgba(255,255,255,.09);--line:rgba(255,255,255,.09);
--txt:#f4f2fb;--dim:#9b99ba;--acc:#ff5a47;--acc2:#ffc65c;--ok:#4fd18b;--bad:#ff7a6b;--skin:#9a6440;
--e0:#d8a070;--e1:#8a4a20;--e2:#2c160a;--nose:#ff0c00;--nosef:#5a3a2a}
body.lapin{--bg:#0d181b;--bg2:#1c3438;--acc:#ff6fae;--acc2:#a8f0c6;--skin:#fff}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0}
body{color:var(--txt);font:16px/1.45 ui-rounded,"SF Pro Rounded",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;min-height:100vh;
background:radial-gradient(1.5px 1.5px at 12% 14%,#fff9 50%,#0000),radial-gradient(1px 1px at 74% 7%,#fff7 50%,#0000),
radial-gradient(1.5px 1.5px at 88% 24%,#fff6 50%,#0000),radial-gradient(1px 1px at 28% 32%,#fff5 50%,#0000),
radial-gradient(1px 1px at 56% 18%,#fff6 50%,#0000),radial-gradient(1px 1px at 8% 44%,#fff4 50%,#0000),
radial-gradient(120% 60% at 50% 0,var(--bg2) 0,var(--bg) 78%) fixed var(--bg);
padding:max(10px,env(safe-area-inset-top)) 16px calc(96px + env(safe-area-inset-bottom))}
.wrap{max-width:460px;margin:auto}
svg.i{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.9;stroke-linecap:round;stroke-linejoin:round;flex:none}
/* en-tête */
header{display:flex;flex-direction:column;align-items:center;padding:4px 0 14px}
#logo{width:126px;height:147px;cursor:pointer;filter:drop-shadow(0 10px 26px rgba(0,0,0,.5));transition:transform .25s}
#logo:active{transform:scale(.94)}
#logo .lid{transform-box:fill-box;transform-origin:center;transform:scaleY(0);animation:bl 5s infinite}
#logo.blink .lid{animation:bl2 .35s}
@keyframes bl{0%,94%,100%{transform:scaleY(0)}97%{transform:scaleY(1)}}
@keyframes bl2{0%,100%{transform:scaleY(0)}45%{transform:scaleY(1)}}
h1{margin:4px 0 6px;font-size:30px;font-weight:700;letter-spacing:.2px}
.pill{display:inline-flex;align-items:center;gap:7px;font-size:13px;color:var(--dim);background:rgba(255,255,255,.06);
border:1px solid var(--line);border-radius:20px;padding:5px 12px}
.pill b{color:var(--txt);font-weight:600}
.dot{width:8px;height:8px;border-radius:50%;background:#6a6886;flex:none}.dot.ok{background:var(--ok);box-shadow:0 0 8px var(--ok)}
.dot.bad{background:var(--bad)}
.batt{display:inline-flex;align-items:center;gap:4px}.batt i{display:inline-block;width:18px;height:9px;border:1.5px solid currentColor;border-radius:3px;position:relative;padding:1px}
.batt i:after{content:"";position:absolute;right:-4px;top:2px;width:2px;height:3px;background:currentColor;border-radius:0 1px 1px 0}
.batt i u{display:block;height:100%;background:var(--ok);border-radius:1px}
/* onglets */
.tab{display:none;animation:in .28s ease}.tab.on{display:block}
@keyframes in{from{opacity:0;transform:translateY(8px)}to{opacity:1;transform:none}}
body.wait main{opacity:.35;pointer-events:none}
body.offline main{opacity:.45;pointer-events:none}
#verrou{display:none}body.lock main,body.lock nav{display:none}#marque{display:none}body.lock #marque{display:block;width:min(270px,72vw);aspect-ratio:4505/971;margin:18px 0 10px;background:url(/logo.svg) center/contain no-repeat}
body.lock #logo,body.lock #status{display:none}body.lock header{flex-direction:column;gap:0;padding:4px 0 16px}body.lock h1{flex:none;margin:0;font-size:19px;font-weight:400;color:var(--dim)}
body.lock #verrou{display:block;animation:in .28s ease}
#verrou p{margin:0 0 14px;color:var(--dim);font-size:15px;line-height:1.45}#verrou .f{margin-bottom:12px}#verrou .btn{width:100%}#code{display:none;text-align:center;font-size:34px;letter-spacing:.3em;padding-left:.3em;margin:0 0 12px;font-variant-numeric:tabular-nums}#verrou.on #code{display:block}#verrou.on #voirCode{background:rgba(255,255,255,.08);border-color:var(--line);box-shadow:none;color:var(--dim);font-weight:400}
#verrou details{margin-top:14px;font-size:14px;color:var(--dim)}#verrou summary{cursor:pointer;padding:4px 0}#verrou details .btn{margin-bottom:12px}#verrou details p{font-size:13px;margin:0}
nav{position:fixed;left:50%;transform:translateX(-50%);bottom:max(12px,env(safe-area-inset-bottom));width:calc(100% - 28px);max-width:440px;
display:flex;gap:4px;padding:6px;border-radius:24px;background:rgba(20,22,44,.78);border:1px solid var(--line);
backdrop-filter:blur(18px) saturate(1.4);-webkit-backdrop-filter:blur(18px) saturate(1.4);box-shadow:0 12px 34px rgba(0,0,0,.45);z-index:5}
nav button{flex:1;display:flex;flex-direction:column;align-items:center;gap:2px;border:0;background:none;color:var(--dim);
font:inherit;font-size:11px;padding:7px 0 5px;border-radius:18px;cursor:pointer;transition:.2s}
nav button.on{color:var(--txt);background:rgba(255,255,255,.1)}
nav button.on svg{color:var(--acc)}
nav button[hidden]{display:none}
/* cartes */
.card{background:var(--card);border:1px solid var(--line);border-radius:24px;padding:16px;margin-bottom:12px}
.top{display:flex;align-items:center;gap:12px}
.top .ic{width:42px;height:42px;border-radius:14px;display:grid;place-items:center;background:rgba(255,255,255,.07);color:var(--acc2)}
.top h2{margin:0;font-size:19px;line-height:1.2}.top small{display:block;color:var(--dim);font-size:13px}
.top>div{flex:1;min-width:0}
.body{transition:opacity .25s}.body.off{opacity:.3;pointer-events:none}
.lbl{color:var(--dim);font-size:12.5px;font-weight:600;letter-spacing:.6px;text-transform:uppercase;margin:20px 2px 10px;display:flex;justify-content:space-between;align-items:baseline}
.lbl b{color:var(--txt);font-weight:600;text-transform:none;letter-spacing:0;font-size:14px}
.tog{position:relative;width:54px;height:32px;flex:none}
.tog input{opacity:0;width:0;height:0;position:absolute}
.tog span{position:absolute;inset:0;background:#3a3858;border-radius:32px;transition:.25s;cursor:pointer}
.tog span:before{content:"";position:absolute;width:26px;height:26px;left:3px;top:3px;background:#fff;border-radius:50%;transition:.25s cubic-bezier(.3,1.4,.6,1);box-shadow:0 2px 6px rgba(0,0,0,.35)}
.tog input:checked+span{background:var(--ok)}
.tog input:checked+span:before{transform:translateX(22px)}
/* pastilles de couleur */
.grid{display:grid;grid-template-columns:repeat(5,1fr);gap:12px 8px}
.tile{display:flex;flex-direction:column;align-items:center;gap:5px;border:0;background:none;color:var(--dim);font:inherit;font-size:11.5px;padding:0;cursor:pointer;position:relative}
.tile small{font-size:11.5px;white-space:nowrap}
.tile.on small{color:var(--txt);font-weight:600}
.sw{width:100%;max-width:54px;aspect-ratio:1;border-radius:50%;position:relative;box-shadow:inset 0 0 0 1px rgba(255,255,255,.12);transition:transform .18s,box-shadow .18s}
.tile:active .sw{transform:scale(.9)}
.tile.on .sw{box-shadow:0 0 0 2.5px var(--bg),0 0 0 4.5px #fff,0 0 18px rgba(255,255,255,.25)}
.iris{background:radial-gradient(circle at 63% 33%,#fff 0 9%,#fff0 10%),radial-gradient(circle,#0a0a12 0 25%,#0000 27%),
radial-gradient(circle,var(--c1) 22%,var(--c2) 60%,var(--c3) 98%)}
.arc{overflow:hidden;background:none}
.arc:before{content:"";position:absolute;inset:0;border-radius:50%;background:conic-gradient(#ff3b3b,#ffb02e,#f5ef3a,#3be06a,#2ec8ff,#5b5bff,#d84cff,#ff3b3b);animation:spin 6s linear infinite}
.arc:after{content:"";position:absolute;inset:0;border-radius:50%;background:radial-gradient(circle at 63% 33%,#fff 0 9%,#fff0 10%),radial-gradient(circle,#0a0a12 0 25%,#0000 27%),radial-gradient(circle,#0000 55%,#0005)}
@keyframes spin{to{transform:rotate(1turn)}}
.badge{position:absolute;right:-3px;bottom:-3px;width:22px;height:22px;border-radius:50%;background:#2a2850;border:2px solid var(--bg);display:grid;place-items:center;color:#fff}
.badge svg{width:12px;height:12px;stroke-width:2.4}
.tile input[type=color]{position:absolute;opacity:0;inset:0;width:100%;height:100%;cursor:pointer}
.glow{box-shadow:0 0 14px -2px var(--g),inset 0 0 0 1px rgba(255,255,255,.18)}
/* styles d'yeux */
.styles{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}
.styles.two2{grid-template-columns:1fr 1fr;margin-top:12px}
.styles button{border:1.5px solid var(--line);background:rgba(0,0,0,.18);border-radius:18px;padding:12px 4px 9px;color:var(--dim);font:inherit;font-size:13.5px;
display:flex;flex-direction:column;align-items:center;gap:7px;cursor:pointer;transition:.2s}
.styles button svg{width:62px;height:62px;filter:drop-shadow(0 4px 10px rgba(0,0,0,.4))}
.styles button.on{border-color:var(--acc);color:var(--txt);font-weight:600;background:rgba(255,255,255,.07);box-shadow:0 0 22px -8px var(--acc)}
/* angle de chaque œil : un disque à tourner */
.angs{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin:16px 0 4px;text-align:center}
.angs>div{min-width:0}.angs>div>b{display:block;font-size:14.5px;margin-bottom:8px}
.disc{display:block;width:100%;max-width:170px;margin:auto;touch-action:none;cursor:grab;border-radius:50%;outline-offset:4px}.disc:active{cursor:grabbing}.disc:focus-visible{outline:2px solid var(--acc2)}
.pas{display:flex;align-items:center;justify-content:center;gap:2px;margin-top:10px}.pas output{min-width:56px;font-size:18px;font-weight:600;font-variant-numeric:tabular-nums}
.pas button{flex:none;width:44px;height:44px;border-radius:14px;border:1px solid var(--line);background:rgba(255,255,255,.08);color:var(--txt);font:inherit;font-size:22px;line-height:1;cursor:pointer}
textarea{width:100%;background:rgba(0,0,0,.3);color:var(--txt);border:1px solid var(--line);border-radius:12px;padding:11px 12px;font:13px/1.4 ui-monospace,Consolas,monospace;outline:none;resize:none;word-break:break-all}textarea:focus{border-color:var(--acc)}
#vaiC{width:44px;height:44px;padding:3px;border-radius:14px;border:1px solid var(--line);background:rgba(255,255,255,.08);flex:none;margin-right:10px;cursor:pointer}
.styles button{position:relative}.styles .ca{position:absolute;top:6px;right:6px;width:22px;height:22px;border-radius:50%;background:#2a2850;color:var(--acc2);display:grid;place-items:center}.styles .ca svg{width:12px;height:12px;filter:none}
/* choix à segments */
.seg{display:flex;background:rgba(0,0,0,.25);border-radius:16px;padding:4px;gap:4px}
.seg button{flex:1;border:0;background:none;color:var(--dim);border-radius:12px;padding:9px 4px;font:inherit;font-size:14.5px;cursor:pointer;
display:flex;align-items:center;justify-content:center;gap:6px;transition:.2s}
.seg button svg{width:18px;height:18px}
.seg button.on{background:var(--acc);color:#fff;font-weight:600;box-shadow:0 4px 14px -4px var(--acc)}
/* curseurs */
.sl{display:flex;align-items:center;gap:10px;color:var(--dim)}
.sl svg{width:18px;height:18px}.sl span:last-child svg{width:24px;height:24px}
[data-i]{display:inline-flex}
input[type=range]{-webkit-appearance:none;appearance:none;flex:1;height:30px;background:none;margin:0;--p:50%}
input[type=range]::-webkit-slider-runnable-track{height:8px;border-radius:8px;background:linear-gradient(90deg,var(--acc2),var(--acc)) 0/var(--p) 100% no-repeat,rgba(255,255,255,.12)}
input[type=range]::-moz-range-track{height:8px;border-radius:8px;background:linear-gradient(90deg,var(--acc2),var(--acc)) 0/var(--p) 100% no-repeat,rgba(255,255,255,.12)}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:26px;height:26px;margin-top:-9px;border-radius:50%;background:#fff;box-shadow:0 2px 8px rgba(0,0,0,.4)}
input[type=range]::-moz-range-thumb{width:26px;height:26px;border:0;border-radius:50%;background:#fff;box-shadow:0 2px 8px rgba(0,0,0,.4)}
/* boutons */
.acts{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:4px}
.act{display:flex;align-items:center;justify-content:center;gap:9px;background:var(--card);border:1px solid var(--line);color:var(--txt);border-radius:18px;
padding:15px 8px;font:inherit;font-size:15px;font-weight:600;cursor:pointer;transition:.15s}
.act svg{color:var(--acc2)}
.act:active,.btn:active{transform:scale(.96)}
.btns{display:flex;gap:10px;margin-top:16px}
.btn{flex:1;background:rgba(255,255,255,.08);color:var(--txt);border:1px solid var(--line);border-radius:14px;padding:12px 8px;font:inherit;font-size:15px;cursor:pointer;
text-align:center;display:flex;align-items:center;justify-content:center;gap:7px;transition:.15s}
.btn.main{background:linear-gradient(135deg,var(--acc),color-mix(in srgb,var(--acc) 70%,var(--acc2)));border-color:transparent;color:#fff;font-weight:600;box-shadow:0 6px 18px -8px var(--acc)}
.btn:disabled{opacity:.4;pointer-events:none}
.chips{display:flex;flex-wrap:wrap;gap:8px}
.chip{display:flex;align-items:center;gap:8px;background:rgba(255,255,255,.07);border:1px solid var(--line);color:var(--txt);border-radius:20px;padding:8px 14px 8px 10px;font:inherit;font-size:14px;cursor:pointer;transition:.2s}
.chip.on{background:rgba(255,255,255,.14);border-color:var(--acc);box-shadow:0 0 16px -6px var(--acc)}
.fx{width:12px;height:12px;border-radius:50%;background:var(--nose);box-shadow:0 0 8px var(--nose)}
.fx-pulsation{animation:pu 1.8s ease-in-out infinite}.fx-clignote{animation:bk .9s steps(1) infinite}.fx-scintille{animation:fl .5s infinite}
.fx-arc-en-ciel{background:conic-gradient(#f33,#fb2,#ef3,#3e6,#2cf,#55f,#d4f,#f33);box-shadow:none;animation:spin 2s linear infinite}
@keyframes pu{50%{opacity:.25}}@keyframes bk{50%{opacity:.08}}@keyframes fl{0%{opacity:1}20%{opacity:.6}40%{opacity:.95}60%{opacity:.7}80%{opacity:1}}
.note{font-size:13.5px;color:var(--dim);margin-top:10px;line-height:1.5}
.note b{color:var(--txt);font-weight:600}
input[type=text],input[type=password],input[type=number],input[type=time],select{width:100%;background:rgba(0,0,0,.3);color:var(--txt);
border:1px solid var(--line);border-radius:12px;padding:11px 12px;font:inherit;font-size:15px;outline:none;transition:border-color .2s}
input:focus,select:focus{border-color:var(--acc)}
.f{margin-top:12px}.f label{display:block;font-size:13px;color:var(--dim);margin-bottom:5px}
.two{display:flex;gap:10px}.two>*{flex:1;min-width:0}
.pl{background:rgba(0,0,0,.2);border:1px solid var(--line);border-radius:18px;padding:12px;margin-top:12px}
.pl.cours{border-color:var(--acc);box-shadow:0 0 0 1px var(--acc)}#seqL .two .two{gap:6px}#seqL .two .two select{flex:1.4;padding-left:9px;padding-right:0}
#lang button{display:flex;align-items:center;justify-content:center;gap:8px}#lang svg{border-radius:2px;flex:none}
.days{display:flex;justify-content:space-between;gap:5px;margin-bottom:10px}
.days button{flex:0 1 42px;min-width:0;aspect-ratio:1;border-radius:50%;border:1px solid var(--line);background:rgba(255,255,255,.05);color:var(--dim);font:inherit;font-size:13px;font-weight:600;cursor:pointer;padding:0}
.days button.on{background:var(--ok);border-color:var(--ok);color:#06210f}
.del{display:flex;align-items:center;gap:5px;background:none;border:none;color:var(--bad);font:inherit;font-size:13px;padding:10px 0 0;cursor:pointer}
.del svg{width:15px;height:15px}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px}

.ok{color:var(--ok)}.new{color:var(--acc2)}
.chg{background:rgba(0,0,0,.22);border-radius:14px;padding:10px 12px;margin-top:10px;font-size:13.5px;color:var(--dim);white-space:pre-line}
.link{display:inline-flex;align-items:center;gap:6px;color:var(--dim);font-size:13px;margin-top:14px;cursor:pointer;position:relative}
.link input{position:absolute;inset:0;opacity:0;cursor:pointer}
.bar{height:8px;background:rgba(255,255,255,.1);border-radius:8px;overflow:hidden;margin-top:12px;display:none}
.bar i{display:block;height:100%;width:0;background:linear-gradient(90deg,var(--acc2),var(--ok));transition:width .3s}
.bar.ind i{width:35%;animation:ind 1.3s ease-in-out infinite}
@keyframes ind{0%{transform:translateX(-100%)}100%{transform:translateX(290%)}}
h3{margin:18px 6px 8px;font-size:12.5px;font-weight:600;letter-spacing:.6px;text-transform:uppercase;color:var(--dim)}
.set{padding:0 14px}.set>*+*{border-top:1px solid var(--line)}.set .top{padding:12px 0}.set .ic{width:36px;height:36px;border-radius:12px}.set h2{font-size:16.5px}
.set small{overflow:hidden;text-overflow:ellipsis}.set .in{padding:0 0 16px}.set .in>:first-child{margin-top:4px}
#crea svg{height:74px;width:auto}#crea .ca svg{height:12px}#crea img{height:74px;filter:drop-shadow(0 4px 10px rgba(0,0,0,.4))}
.mini header{flex-direction:row;gap:12px;padding:2px 4px 8px}.mini #logo{width:44px;height:52px}.mini h1{flex:1;min-width:0;margin:0;font-size:21px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
details>summary{list-style:none;cursor:pointer}
.steps{margin:14px 0 12px;padding-left:22px;line-height:1.55;font-size:15px}.steps li{margin:7px 0;padding-left:4px}.steps li::marker{color:var(--acc);font-weight:700}.steps svg{width:19px;height:19px;vertical-align:-4px}#hsPre a{display:block;margin-top:6px;color:var(--acc2);font-weight:600;overflow-wrap:anywhere}#hsPre{margin:4px 0 14px}#hsPre:empty{display:none}
details>summary::-webkit-details-marker{display:none}
details .chev{transition:transform .25s;color:var(--dim)}details[open] .chev{transform:rotate(90deg)}
#toast{position:fixed;left:50%;bottom:calc(92px + env(safe-area-inset-bottom));transform:translate(-50%,20px);opacity:0;pointer-events:none;
background:rgba(30,32,60,.95);border:1px solid var(--line);color:var(--txt);padding:10px 16px;border-radius:16px;font-size:14px;
box-shadow:0 10px 30px rgba(0,0,0,.45);transition:.3s;max-width:calc(100% - 40px);text-align:center;z-index:6;display:flex;gap:8px;align-items:center}
#toast.show{opacity:1;transform:translate(-50%,0)}#toast.bad{border-color:var(--bad)}
footer{text-align:center;color:var(--dim);font-size:12px;margin:18px 0 4px}footer .v{opacity:.6}footer a{color:var(--acc2);text-decoration:none;font-weight:600}.credit{margin-top:6px;line-height:1.6}.ide{display:inline-block;margin-top:14px;padding:6px 0;color:var(--acc2);font-size:14px;font-weight:600;text-underline-offset:3px}footer .ko{display:inline-block;margin-top:12px;padding:9px 18px;border-radius:20px;border:1px solid var(--line);background:var(--card2);color:var(--txt)}
</style></head><body class="wait"><div class="wrap">
<header>
<div id="marque" role="img" aria-label="GlowEyes"></div><svg id="logo" viewBox="0 0 120 120"></svg>
<h1 id="name">GlowEyes</h1><div class="pill" id="status"><span class="dot"></span>…</div>
</header>
<form class="card" id="verrou"><div class="top" style="margin-bottom:12px"><span class="ic" data-i="lock"></span><h2 data-t="lk"></h2></div>
<p id="lkTxt" data-t="lkQr"></p><input type="text" id="code" inputmode="numeric" autocomplete="one-time-code" maxlength="6" placeholder="······">
<button type="button" class="btn main" id="voirCode" data-t="lkShow"></button>
<details><summary data-t="lkAlt"></summary><div class="f"><label id="lkWifi" data-t="lkP"></label><input type="password" id="cle" autocomplete="current-password" autocapitalize="none" spellcheck="false"></div>
<button class="btn" id="ouvrir" data-t="lkGo"></button><p data-t="lkNo"></p></details></form>
<main>
<section class="tab" id="t0">
<div class="card" id="suQ" style="display:none"><h2 data-t="su"></h2><div class="note" style="margin-top:6px" data-t="suT"></div><div class="btns"><button class="btn" id="suN" data-t="suN"></button><button class="btn" id="suO" data-t="suO"></button></div></div>
<div class="card" id="esQ" style="display:none"><h2 id="esH"></h2><div class="note" id="esP" style="margin-top:6px"></div><div class="btns"><button class="btn" id="esL" data-t="esL"></button><button class="btn main" id="esK" data-t="esK"></button></div></div>
<div class="card">
<div class="top"><span class="ic" data-i="eye"></span><div><h2 data-t="eyes"></h2><small id="eyesSub"></small></div>
<label class="tog"><input type="checkbox" id="eyesOn"><span></span></label></div>
<div class="body" id="eyesBody">
<div class="lbl"><span data-t="bright"></span><b id="eyesLumV"></b></div>
<div class="sl"><span data-i="sun"></span><input type="range" id="eyesLum" min="8" max="255"><span data-i="sun"></span></div>
<div class="lbl"><span data-t="color"></span><b id="tintName"></b></div>
<div class="grid" id="tints"></div>
<div class="lbl"><span data-t="styleL"></span></div>
<div class="styles" id="styles"></div><a class="link ide" id="ideeL" target="_blank" rel="noopener" data-t="ideeL"></a>
<div class="lbl"><span data-t="fond"></span><b id="fondName"></b></div>
<div class="grid" id="fonds"></div>
<div class="lbl"><span data-t="lids"></span><b id="lidName"></b></div>
<div class="grid" id="lids"></div>
<div class="lbl"><span data-t="mood"></span></div>
<div class="seg" id="moods"></div>
<div class="lbl"><span data-t="hum"></span><b id="humName"></b></div>
<div class="styles" id="hums"></div>
<div id="seqB"><div class="note" style="margin-top:14px" data-t="seqTxt"></div><div id="seqL"></div>
<div class="btns"><button class="btn" id="seqAdd" data-t="seqAdd"></button></div>
<div class="row" style="margin-top:14px"><b data-t="seqM"></b><label class="tog"><input type="checkbox" id="seqM"><span></span></label></div></div>
</div></div>
<div class="acts" id="eyesActs"><button class="act" id="blink"><span data-i="blink"></span><span data-t="blink"></span></button>
<button class="act" id="wink"><span data-i="wink"></span><span data-t="wink"></span></button></div>
</section>

<section class="tab" id="t1">
<div class="card">
<div class="top"><span class="ic" data-i="nose"></span><div><h2 data-t="nose"></h2><small id="noseSub"></small></div>
<label class="tog"><input type="checkbox" id="noseOn"><span></span></label></div>
<div class="body" id="noseBody">
<div class="lbl"><span data-t="bright"></span><b id="noseLumV"></b></div>
<div class="sl"><span data-i="sun"></span><input type="range" id="noseLum" min="1" max="255"><span data-i="sun"></span></div>
<div class="lbl"><span data-t="color"></span></div>
<div class="grid" id="noseCols"></div>
<div class="lbl"><span data-t="effect"></span></div>
<div class="chips" id="fx"></div>
</div></div>
</section>

<section class="tab" id="t2">
<div class="card">
<div class="top"><span class="ic" data-i="clock"></span><div><h2 data-t="prog"></h2><small id="clock"></small></div>
<label class="tog"><input type="checkbox" id="progOn"><span></span></label></div>
<div class="note" data-t="progOn"></div>
<div class="note" id="progNow"></div>
<div id="plages"></div>
<div class="btns"><button class="btn" id="plAdd"><span data-i="plus"></span><span data-t="add"></span></button>
</div>
</div>
<div class="card">
<div class="top"><span class="ic" data-i="globe"></span><div><h2 data-t="tz"></h2></div></div>
<div class="f"><select id="tz"></select></div>
</div>
</section>

<section class="tab" id="t3">
<h3 data-t="grpMe"></h3><div class="card set">
<details><summary class="top"><span class="ic" data-i="paw"></span><div><h2 data-t="who"></h2><small id="whoSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="styles two2" id="crea"></div><p class="note" id="autN" data-t="autN" style="display:none"></p>
<div class="f"><label data-t="nomL"></label><input type="text" id="nomIn" maxlength="24" autocomplete="off"></div>
<div class="btns"><button class="btn main" id="whoSave" data-t="saveRestart"></button></div>
</div></details>
<details><summary class="top"><span class="ic" data-i="globe"></span><div><h2>Langue · Language</h2><small id="langSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="seg" id="lang"><button data-l="fr"><svg viewBox="0 0 60 40" width="21" height="14" aria-hidden="true"><path fill="#fff" d="M0 0h60v40H0z"/><path fill="#0055A4" d="M0 0h20v40H0z"/><path fill="#EF4135" d="M40 0h20v40H40z"/></svg>Français</button><button data-l="en"><svg viewBox="0 0 60 40" width="21" height="14" aria-hidden="true"><path fill="#012169" d="M0 0h60v40H0z"/><path stroke="#fff" stroke-width="8" d="M0 0l60 40M60 0L0 40"/><path fill="#C8102E" d="M0 0l30 20h-4.8L0 3.2zM60 0L30 20v-3.2L55.2 0zM60 40L30 20h4.8L60 36.8zM0 40l30-20v3.2L4.8 40z"/><path stroke="#fff" stroke-width="13" d="M30 0v40M0 20h60"/><path stroke="#C8102E" stroke-width="8" d="M30 0v40M0 20h60"/></svg>English</button></div>
</div></details>
<details id="hs"><summary class="top"><span class="ic" data-i="phone"></span><div><h2 data-t="hs"></h2><small data-t="hsSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in"><div class="note" id="hsPre"></div><div class="seg" id="hsOs"><button>iPhone · iPad</button><button>Android</button></div><ol class="steps" id="hsSteps"></ol><div class="note" id="hsNote"></div></div></details>
</div>

<h3 data-t="grpNet"></h3><div class="card set">
<details><summary class="top"><span class="ic" data-i="wifi"></span><div><h2 data-t="wifi"></h2><small id="wifiSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="note" id="netState"></div>
<div class="f"><label data-t="ssid"></label><div class="two"><input type="text" id="ssid" list="ssids" autocomplete="off" style="flex:3">
<button class="btn" id="scan" style="margin:0"><span data-i="search"></span></button></div><datalist id="ssids"></datalist></div>
<div class="f"><label data-t="pass"></label><input type="password" id="wpass" autocomplete="new-password"></div>
<div class="btns"><button class="btn" id="netForget" data-t="forget"></button><button class="btn main" id="netSave" data-t="saveRestart"></button></div>
<div class="note" id="netNote"></div>
</div></details>
<details><summary class="top"><span class="ic" data-i="home"></span><div><h2>Home Assistant</h2><small id="haSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="two"><div class="f" style="flex:3"><label data-t="host"></label><input type="text" id="mhost" placeholder="192.168.1.10"></div>
<div class="f"><label>Port</label><input type="number" id="mport"></div></div>
<div class="two"><div class="f"><label data-t="user"></label><input type="text" id="muser" autocomplete="off"></div>
<div class="f"><label data-t="pass"></label><input type="password" id="mpass" autocomplete="new-password"></div></div>
<div class="btns"><button class="btn main" id="mqSave" data-t="saveRestart"></button></div>
<div class="note" data-t="haNote"></div>
</div></details>
</div>

<h3 data-t="grpPk"></h3><div class="card set">
<details id="pkB"><summary class="top"><span class="ic" data-i="lock"></span><div><h2 data-t="pk"></h2><small id="pkSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in"><div class="note" id="pkTxt"></div>
<div id="dlB"><div class="note" id="dlT" style="margin-top:12px"></div><div class="btns"><button class="btn main" id="dlGo" data-t="dlGo"></button></div></div>
<div class="f"><label data-t="pkNum"></label><div class="two"><input type="text" id="pkNum" readonly style="flex:3;letter-spacing:.08em"><button class="btn" id="pkCopy" data-t="pkCopy" style="margin:0"></button></div></div>
<div id="pkCle"><div class="note" id="c3N" data-t="c3N" style="margin-top:12px;color:var(--acc)"></div><div id="esB" class="pkA"><div class="btns" style="margin:14px 0 6px"><button class="btn main" id="esGo" data-t="es"></button></div><div class="note" data-t="esN"></div></div><div class="btns pkA" style="margin:14px 0 6px"><button class="btn" id="pkBuy" data-t="pkBuy"></button></div><div class="note pkA" id="pkAtt" data-t="pkAtt"></div><details id="pkMan" style="margin-top:14px"><summary class="link" id="pkManT" data-t="pkMan"></summary><div class="f"><label data-t="pkKey"></label><textarea id="pkIn" rows="3" autocomplete="off" autocapitalize="off" spellcheck="false"></textarea></div>
<div class="btns"><button class="btn" id="pkGo" data-t="pkGo"></button></div></details><button class="link" id="prGo" data-t="prGo"></button><button class="link pkA" id="trGo" data-t="trK" style="background:none;border:0;padding:12px 0 0;font:inherit;color:inherit;text-align:left;text-decoration:underline;text-underline-offset:3px"></button></div>
</div></details>
<details id="tuB"><summary class="top"><span class="ic" data-i="eye"></span><div><h2 data-t="tu"></h2><small data-t="tuSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in"><div class="note" data-t="tuHint"></div><div id="tuL"></div>
<div class="row" style="margin-top:18px"><div><b data-t="vai"></b><div class="note" style="margin-top:4px" data-t="vaiH"></div></div><input type="color" id="vaiC" aria-label="couleur"><label class="tog"><input type="checkbox" id="vai"><span></span></label></div>
<div class="btns"><button class="btn" id="tu0" data-t="tu0"></button><button class="btn main" id="tuOk" data-t="save"></button></div>
</div></details>
<details id="paB"><summary class="top"><span class="ic" data-i="blink"></span><div><h2 data-t="pa"></h2><small data-t="paSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in"><div class="note" data-t="paHint"></div><div id="paL"></div>
<div class="btns"><button class="btn" id="pa0" data-t="tu0"></button><button class="btn main" id="paOk" data-t="save"></button></div>
</div></details>
<div class="top li" id="srR"><span class="ic" data-i="eye"></span><div><h2 data-t="sr"></h2><small data-t="srS"></small></div>
<label class="tog"><input type="checkbox" id="srOn"><span></span></label></div>
<div class="top li" id="ledR"><span class="ic" data-i="nose"></span><div><h2 data-t="led"></h2><small id="ledSub"></small></div>
<label class="tog"><input type="checkbox" id="ledOn"><span></span></label></div>
<div class="top li" id="qrR"><span class="ic" data-i="lock"></span><div><h2 data-t="qr"></h2><small data-t="qrS"></small></div>
<label class="tog"><input type="checkbox" id="qrOn"><span></span></label></div>
<details id="angB"><summary class="top"><span class="ic" data-i="turn"></span><div><h2 data-t="ang"></h2><small id="angSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="note" data-t="angHint"></div>
<div class="angs" id="angs"></div>
<div class="btns"><button class="btn" id="angMir" data-t="angMir"></button><button class="btn" id="ang0" data-t="ang0"></button></div>
<div class="note" id="angNote"></div>
<div class="btns"><button class="btn main" id="angOk" data-t="save"></button></div>
</div></details>
</div>

<h3 data-t="grpHw"></h3><div class="card set">
<details><summary class="top"><span class="ic" data-i="eye"></span><div><h2 data-t="scr"></h2><small id="scrSub"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div class="styles two2" id="scr"></div>
<div class="note" data-t="scrHint"></div>
</div></details>
<div class="top li"><span class="ic" data-i="bat"></span><div><h2 data-t="batExt"></h2><small id="batHint"></small></div>
<label class="tog"><input type="checkbox" id="batExt"><span></span></label></div>
<div class="top li"><span class="ic" data-i="wifi"></span><div><h2 data-t="paT"></h2><small id="paH"></small></div>
<label class="tog"><input type="checkbox" id="paTj"><span></span></label></div>
<div class="in" id="paZ"><div class="f"><label for="paD" data-t="paDL"></label><input id="paD" type="number" inputmode="numeric" min="1" max="240"></div></div>
<div class="top li"><span class="ic" data-i="wifi"></span><div><h2 data-t="ecT"></h2><small id="ecH"></small></div>
<label class="tog"><input type="checkbox" id="ecC"><span></span></label></div>
<details><summary class="top"><span class="ic" data-i="dl"></span><div><h2 data-t="upd"></h2><small id="verState"></small></div><span class="chev" data-i="chev"></span></summary>
<div class="in">
<div id="updState"></div>
<div class="btns" id="updBox"><button class="btn main" id="updBtn"></button></div>
<div class="row" id="autoBox" style="margin-top:16px"><div><b data-t="autoU"></b><div class="note" style="margin-top:4px" data-t="autoH"></div></div><label class="tog"><input type="checkbox" id="autoU"><span></span></label></div>
<div class="row" id="suB" style="margin-top:16px"><div><b data-t="suR"></b><div class="note" style="margin-top:4px" data-t="suT"></div></div><label class="tog"><input type="checkbox" id="suC"><span></span></label></div>
<label class="link"><span data-i="file"></span><span data-t="upload"></span><input type="file" id="maj" accept=".bin"></label>
<div id="fic" style="display:none"><div class="note" id="ficT"></div><div class="btns"><button class="btn main" id="ficB"></button></div></div>
<div class="row" id="nfB" style="margin-top:16px"><div><b data-t="nf"></b><div class="note" style="margin-top:4px" id="nfT"></div></div></div><div class="btns"><button class="btn" id="rpGo" data-t="rpGo"></button><button class="btn" id="nfGo" data-t="nfGo"></button></div>
<div class="bar" id="bar"><i></i></div>
<div id="dmB" style="margin-top:16px"><b data-t="dmT"></b><div class="note" style="margin-top:4px" id="dmL"></div></div>
<div style="margin-top:16px"><b data-t="dgT"></b><div class="note" style="margin-top:4px" id="dgM" role="status"></div>
<pre id="dgP" tabindex="0" style="display:none;max-height:220px;overflow:auto;white-space:pre-wrap;overflow-wrap:anywhere;font-size:12px;margin:10px 0 0;user-select:text;-webkit-user-select:text"></pre>
<div class="btns"><button class="btn" id="dgGo" data-t="dgGo"></button><button class="btn main" id="dgS" data-t="dgS" style="display:none"></button><button class="btn" id="dgC" data-t="dgC" style="display:none"></button></div></div>
</div></details>
</div>
<footer><div class="v" id="foot"></div><div class="credit"><span data-t="by"></span> <a href="https://3dprintmyidea.fr" target="_blank" rel="noopener">3DPrint My Idea</a><br><a href="https://makerworld.com/en/@3DPrintMyIDea" target="_blank" rel="noopener" data-t="mwLike"></a><br><a class="ko" href="https://ko-fi.com/3dprintmyidea" target="_blank" rel="noopener" data-t="koLike"></a></div></footer>
</section>
</main>
</div>
<nav id="nav"></nav>
<div id="toast"></div>
<script>
const FR=(localStorage.getItem('lang')||navigator.language||'').startsWith('fr');
const T=FR?{eyes:'Yeux',nose:'Nez',color:'Couleur',bright:'Luminosité',blink:'Cligner',wink:"Clin d'œil",effect:'Effet',custom:'Perso',rainbow:'Arc-en-ciel',
hs:"Sur l'écran d'accueil",hsSub:'Ouvrir comme une vraie appli',hsIos:['Ouvre cette page dans <b>Safari</b>.','Touche <b>Partager</b> {s}. Il est parfois rangé derrière le bouton <b>···</b>.',"Choisis <b>Sur l'écran d'accueil</b>, puis <b>Ajouter</b>."],hsAnd:['Ouvre cette page dans <b>Chrome</b>.','Touche le menu <b>⋮</b> en haut à droite.',"Choisis <b>Ajouter à l'écran d'accueil</b>, puis <b>Créer un raccourci</b> si Chrome le propose."],
hsNoteI:"Au premier lancement, l'icône peut redemander le code une fois : c'est normal.",hsNoteA:"Avec Samsung Internet : menu <b>≡</b>, <b>Ajouter à</b>, puis <b>Écran d'accueil</b>.",hsIp:"Ouvre d'abord cette adresse : elle ne change jamais, l'icône marchera toujours.",hsPa:"Relie d'abord {c} au WiFi de la maison, puis ouvre l'appli depuis ce WiFi : l'icône marchera sans changer de réseau.",hsPc:'À faire depuis ton téléphone, sur le WiFi de la maison.',
lids:'Paupières',lidN:['D\'origine','Blanc','Crème','Beige','Caramel','Brun','Gris','Noir','Rose'],mood:'Caractère',styleL:'Style',stl:{'réaliste':'Réaliste',manga:'Manga',chibi:'Chibi'},who:'Créature et nom',grpMe:'Mon GlowEyes',grpNet:'Connexion',grpHw:'Matériel et mise à jour',nomL:'Nom (et WiFi)',wifi:'WiFi de la maison',
crs:{autre:'Autre créature',renne:'Renne',lapin:'Lapin'},on:'Connecté',off:'Hors ligne',lit:'Allumés',unlit:'Éteints',litN:'Allumé',unlitN:'Éteint',
tabs:['Yeux','Nez','Horaires','Réglages'],prog:"Heures d'allumage",progOn:"Allumé pendant les plages ci-dessous, éteint en dehors. Entre deux, tu peux toujours l'allumer ou l'éteindre à la main.",
nowOn:'En ce moment : dans une plage, allumé',nowOff:'En ce moment : hors plage, éteint',progOff:"Programmation coupée : allumage et extinction à la main seulement.",progNone:'Aucune plage : ajoute-en une pour programmer.',add:'Ajouter',tz:'Fuseau horaire',
by:'Créé par',mwLike:'♥ Suivre et liker sur MakerWorld',save:'Enregistrer',saved:'Enregistré',from:'Allumé de',to:'jusqu\'à',del:'Supprimer',clock:'Il est ',unknown:'Heure inconnue',
days:['L','M','M','J','V','S','D'],ssid:'Nom du WiFi',pass:'Mot de passe',
host:'Adresse de Home Assistant (MQTT)',user:'Utilisateur',forget:'Oublier',saveRestart:'Enregistrer',
netNote:"Avec le WiFi de la maison : heure exacte, mises à jour et Home Assistant. Le WiFi {n} reste disponible.",
haNote:'Les commandes apparaissent toutes seules dans Home Assistant (intégration MQTT).',
kept:'inchangé',netOk:'Connecté à',netNo:'Pas de WiFi maison',netTry:'Connexion à',mqttOk:'Connecté',mqttNo:'Non connecté',mqttNone:'Non configuré',
restart:'{C} redémarre…',upd:'Mise à jour et dépannage',check:'Rechercher une mise à jour',install:'Installer la version ',upload:'Installer un fichier .bin officiel',autN:'Une créature à toi : les yeux regardent droit devant, sans LED. Règle ensuite la rotation, la position et la forme des paupières dans Option.',sigNo:'fichier non signé. Prends {F} sur la page GitHub de GlowEyes, version 1.12 ou plus récente.',ficLu:'Contrôle du fichier…',ficDeja:'déjà installée',sigCard:'ce fichier est prévu pour une autre carte.',
signed:"✓ Programme signé par l'atelier",unsigned:'Origine du programme non vérifiée',autoU:'Mise à jour automatique',autoH:"Installe les nouvelles versions toute seule, deux jours après les avoir trouvées : au démarrage, la nuit ou yeux éteints. Tes réglages sont gardés.",autoOn:'✓ Mise à jour automatique activée',autoOff:'Mise à jour automatique désactivée',uptodate:'À jour',avail:'Nouvelle version',needNet:'Il faut le WiFi de la maison pour chercher les mises à jour.',
updating:"Mise à jour en cours, suis l'avancement sur les yeux…",done:'Mis à jour, redémarrage…',fail:'Échec : ',
scr:"Modèle d'écran",scrs:['Carte ronde','Carte carrée'],scrAuto:'automatique',ang:'Angle des yeux',angHint:"Place-toi face au personnage : son œil droit est à gauche, comme ici. Tourne chaque disque jusqu'à ce que la ligne soit droite sur l'œil, flèche verte vers le haut, puis enregistre.",angEye:['Œil gauche','Œil droit'],angMir:'Copier en miroir',ang0:'Remettre à 0°',angOff:"Allume d'abord les yeux pour voir la ligne d'horizon.",angSame:'Les deux yeux partagent la même image : animation la plus fluide.',angDiff:'Angles différents : la carte calcule deux images, le mouvement est un peu moins fluide. Deux angles en miroir (+20° et -20°) évitent cela.',scrHint:"Regarde la forme de la carte derrière l'écran. Si les paupières se ferment de bas en haut, choisis l'autre.",
ecT:'WiFi économe',ecH:'À essayer si {c} redémarre tout seul une fois relié à la box : la radio tire moins de courant. Portée plus courte.',dmT:'Derniers démarrages',dmN:'redémarrage normal',dmE:'branchement ou coupure de courant',dmV:'tension trop basse',dmX:'plantage du programme',dmU:'bouton ou prise USB',dmS:'autre',dmA:'après au moins ',dmZ:'après moins de 15 s',dmC:'Plusieurs coupures de courant rapprochées : essaie un autre câble, puis un autre chargeur, ou active « WiFi économe ».',dgT:"Envoyer un diagnostic",dgH:"Pour un dépannage : voici exactement ce qui partira. Ni ton WiFi, ni ton adresse, ni le nom de ta créature.",dgGo:"Préparer un diagnostic",dgS:"Envoyer",dgC:"Copier",dgOk:"Bien reçu. Donne ce code à l'atelier : ",dgOff:"Pas d'internet ici : copie le diagnostic et colle-le dans ton message.",dgW:"Trop d'envois : réessaie dans une heure.",dgF:"L'envoi n'est pas ouvert : copie le diagnostic et colle-le dans ton message.",dgCo:"Diagnostic copié",dmQ:"Le programme a planté : une capture de cette liste aide l'atelier à corriger.",
paT:'WiFi GlowEyes toujours allumé',paOui:'Le WiFi de {c} ne se coupe jamais. Consomme un peu plus.',paDL:'Durée avant coupure, sans téléphone connecté (minutes)',paNon:'Coupé après {m} min sans téléphone : l\'appli passe ensuite par la box. Pour le retrouver, éteindre puis rallumer. Il revient tout seul si la box est perdue.',paExt:'Reste allumé tant que {c} n\'est pas sur ta box, pour que la batterie externe ne se coupe pas.',paSeul:'Coupé après {m} min sans téléphone. Au-delà, il faut éteindre puis rallumer pour le retrouver.',batExt:'Sur batterie externe',batHint:'Garde {c} toujours éveillé, sinon la batterie se coupe toute seule.',batAsk:'{C} va redémarrer pour appliquer ce réglage. Continuer ?',ideeL:'Une idée d\'œil, d\'humeur ou d\'animation ? Propose-la !',koLike:'☕ Offrir un café sur Ko-fi',
lk:'Première visite',lkQr:"Un code à 6 chiffres va s'afficher sur les yeux. À faire une seule fois par téléphone ou ordinateur.",lkType:'Tape le code affiché sur les yeux.',lkShow:'Afficher le code',lkNew:'Afficher un nouveau code',lkCode:'Code incorrect',lkAlt:'Utiliser le mot de passe',lkP:'Mot de passe du WiFi {w}',lkGo:'Ouvrir',lkNo:"C'est le WiFi créé par l'appareil, pas celui de ta box. Mot de passe perdu ? Allume-le 3 fois de suite, en moins de 5 secondes à chaque fois : il s'affiche sur l'œil.",lkBad:'Mot de passe incorrect',lkOld:'QR code expiré : affiche le code',lkWait:'Attends un peu, puis réessaie',
prGo:'Vendeur : mon espace GlowEyes PRO',c3N:"Ta carte est une ESP32-C3 : GlowEyes+ y marche, mais les animations sont nettement moins fluides que sur une carte à deux cœurs comme l'ESP32-S3. Fais l'essai avant d'acheter.",dlGo:'Réessayer',dlRe:(v,n,c,e,d)=>v+' : tentative '+n+' interrompue'+(c?", le courant de l'appareil s'est coupé. Vérifie le câble et le chargeur.":e?' ('+e+').':'.')+(d>=0?' Nouvelle tentative '+(d<5?'maintenant.':'dans '+(d<90?d+' s.':Math.round(d/60)+' min.')):''),nf:'Un souci ?',rpGo:'Réparer',rpH:'<b>Réparer</b> : réinstalle la dernière version et garde tes réglages.<br>',rpOn:"C'est parti : suis l'avancement sur les yeux, sans rien débrancher. Tes réglages sont gardés.",nfGo:'Remettre à neuf',nfH:"<b>Remettre à neuf</b> : réinstalle la dernière version et efface tous les réglages : nom, couleurs, horaires, WiFi, Home Assistant. Ta licence GlowEyes+ est gardée.",nfHs:"Pas de WiFi maison : les réglages seront effacés, sans rien télécharger. Ta licence GlowEyes+ est gardée.",nfA:'Effacer tous les réglages et repartir de zéro ? Impossible de revenir en arrière.',nfOn:"C'est parti : suis l'avancement sur les yeux, sans rien débrancher. À la fin, un QR code s'affiche dessus : scanne-le avec l'appareil photo pour te reconnecter. En cas d'échec, rien n'est effacé.",nfOs:"Réglages effacés. Un QR code s'affiche sur les yeux : scanne-le avec l'appareil photo pour te reconnecter.",majTo:v=>'Passage en version '+v+" : suis l'avancement sur les yeux…",majOk:(a,b)=>'Mise à jour réussie : '+a+' → '+b,dlN:['','GlowEyes+','GlowEyes PRO'],dlOn:v=>v+' se télécharge sur ton appareil. Compte une minute, suis l\'avancement sur les yeux. Tes réglages restent.',dlNet:v=>'Pour télécharger '+v+', connecte d\'abord ton appareil au WiFi de la maison, un peu plus haut.',dlKo:(v,e)=>v+' n\'a pas pu être téléchargé ('+e+'). L\'appareil réessaiera tout seul.',pkMan2:'J\'ai une clé GlowEyes PRO',grpPk:'Option',pk:'GlowEyes+',pkOn:'✓ Débloqué sur cet appareil',pkOff:'À débloquer',pkTxt:"Pour une créature qui n'a pas été dessinée pour GlowEyes : angle, position et taille de chaque œil, forme des paupières, regards spéciaux (chat, dragon, robot…), couleur du fond de l'œil et humeurs, avec séquences. Un seul paiement : à vie pour cet appareil, avec toutes les améliorations futures du pack.",pkTxtOn:'Merci ! La clé est gardée dans cet appareil, même après une remise à zéro. Une fois par jour, il vérifie auprès de 3DPrint My Idea que la licence est en service : seul son numéro est envoyé.',pkNum:"Numéro de l'appareil",pkCopy:'Copier',pkCopied:'Numéro copié',pkKey:'Clé reçue',pkBuy:'Obtenir GlowEyes+',es:'Essayer 30 minutes, gratuit',esN:"Une seule fois. L'appareil télécharge une version d'essai, en donnant son numéro à 3DPrint My Idea. Elle s'efface toute seule à la fin, et tes réglages restent. Le temps ne compte que quand les yeux sont allumés.",esC:m=>`Essai en cours · ${m} min`,esT:"Profites-en pour tout essayer. À la fin, tes réglages restent en mémoire et reviennent dès que tu prends le pack.",esF:'Essai terminé',reN:['','Licence retirée','Licence passée sur un autre appareil'],reT:"Le pack est verrouillé sur cet appareil, tes réglages sont gardés. Une erreur ? Écris à 3DPrint My Idea avec le numéro ci-dessous.",esFT:"Tes réglages sont gardés : ils reviennent dès que tu prends le pack. À vie pour cet appareil, avec toutes les améliorations futures.",esL:'Plus tard',esK:'Garder le pack',esGo:"C'est parti pour 30 minutes !",trK:"J'ai changé de carte",pkAtt:'Le paiement se fait sur 3dprintmyidea.fr. Au retour, GlowEyes+ se débloque tout seul.',pkMan:"J'ai déjà une clé",pkWeb:"Ton téléphone n'a pas accès à internet. Connecte GlowEyes au WiFi de la maison, puis réessaie.",su:'Aider GlowEyes ?',suT:"À l'allumage puis une fois par jour, GlowEyes peut dire à 3DPrint My Idea sa version, sa carte et sa créature. Jamais ton nom ni ton réseau.",suO:"D'accord",suN:'Non merci',suR:'Statistiques anonymisées',pkGo:'Débloquer',pkBad:"Cette clé ne correspond pas à cet appareil. Vérifie qu'elle est copiée en entier.",pkYes:'Débloqué, merci !',
tu:'Position et taille',tuSub:'Place le regard dans ton ouverture',tuHint:"Le regard reste fixe pendant le réglage : regarde le personnage de face et bouge les curseurs jusqu'à ce que l'œil soit bien placé.",tuN:["Extérieur ↔ nez","Haut ↔ bas","Taille de l'iris","Taille de la pupille","Amplitude du regard"],tu0:"Remettre d'origine",vai:'Yeux vairons',vaiH:"Une autre couleur pour l'œil droit du personnage.",rg:{chat:'Chat',dragon:'Dragon',chevre:'Chèvre',coeur:'Cœur',etoile:'Étoile',hypnose:'Hypnose',robot:'Robot',gecko:'Gecko',poulpe:'Poulpe',givre:'Givre',lune:'Lune',braise:'Braise',galaxie:'Galaxie',flamme:'Flamme',engrenage:'Engrenage',vampire:'Vampire',soif:'Soif de sang',fantome:'Fantôme',zombie:'Zombie',loup:'Loup-garou',sorciere:'Sorcière',cousu:'Créature cousue'},
sr:'Sourcils dessinés',srS:'À couper si la créature a déjà les siens',qr:'Masquer les QR codes',qrS:'Pour une créature exposée au public. Trois allumages rapides les font revenir.',led:'LED lumineuse',ledS:'WS2812B, fil DIN sur la broche ',hum:'Humeur',hu:{aucune:'Naturelle',fache:'Fâché',triste:'Triste',joyeux:'Joyeux',endormi:'Endormi',surpris:'Surpris',effraye:'Effrayé',mefiant:'Méfiant',curieux:'Curieux',amoureux:'Amoureux',etourdi:'Étourdi',auto:'Changeante',sequence:'Séquence'},fond:"Fond de l'œil",fondN:['Origine','Blanc','Noir','Rouge','Orange','Jaune','Vert','Bleu','Violet'],
seqTxt:'Les étapes se suivent en boucle. Celle en cours est entourée.',seqAdd:'+ Ajouter une étape',seqM:'Ordre au hasard',seqH:'Humeur',seqD:'Durée',
pa:'Forme des paupières',paSub:"Pour suivre l'ouverture de ta créature",paHint:"Le regard reste fixe pendant le réglage. Ces paupières restent en place avec toutes les humeurs.",paN:['Paupière du haut','Paupière du bas','Pente : extérieur ↔ nez','Arrondi du haut'],
moods:{calme:'Calme',normal:'Normal',vif:'Vif'}}
:{eyes:'Eyes',nose:'Nose',color:'Colour',bright:'Brightness',blink:'Blink',wink:'Wink',effect:'Effect',custom:'Custom',rainbow:'Rainbow',
hs:'Home screen icon',hsSub:'Open it like a real app',hsIos:['Open this page in <b>Safari</b>.','Tap <b>Share</b> {s}. It may be behind the <b>···</b> button.','Choose <b>Add to Home Screen</b>, then <b>Add</b>.'],hsAnd:['Open this page in <b>Chrome</b>.','Tap the <b>⋮</b> menu at the top right.','Choose <b>Add to Home screen</b>, then <b>Create shortcut</b> if Chrome offers it.'],
hsNoteI:'The first time, the icon may ask for the code once more: this is normal.',hsNoteA:'With Samsung Internet: <b>≡</b> menu, <b>Add to</b>, then <b>Home screen</b>.',hsIp:'Open this address first: it never changes, so the icon will always work.',hsPa:'First connect {c} to your home WiFi, then open the app from that WiFi: the icon will work without switching networks.',hsPc:'Do this from your phone, on your home WiFi.',
lids:'Eyelids',lidN:['Original','White','Cream','Beige','Caramel','Brown','Grey','Black','Pink'],mood:'Mood',styleL:'Style',stl:{'réaliste':'Realistic',manga:'Manga',chibi:'Chibi'},who:'Creature and name',grpMe:'My GlowEyes',grpNet:'Connection',grpHw:'Hardware and updates',nomL:'Name (and WiFi)',wifi:'Home WiFi',
crs:{autre:'Another creature',renne:'Reindeer',lapin:'Bunny'},on:'Connected',off:'Offline',lit:'On',unlit:'Off',litN:'On',unlitN:'Off',
tabs:['Eyes','Nose','Schedule','Settings'],prog:'On hours',progOn:'On during the time slots below, off the rest of the time. In between, you can still switch it on or off by hand.',
nowOn:'Right now: inside a slot, on',nowOff:'Right now: outside the slots, off',progOff:'Schedule off: switched on and off by hand only.',progNone:'No time slot yet: add one to set a schedule.',add:'Add',tz:'Time zone',
by:'Made by',mwLike:'♥ Follow and like on MakerWorld',save:'Save',saved:'Saved',from:'On from',to:'until',del:'Remove',clock:'It is ',unknown:'Time unknown',
days:['M','T','W','T','F','S','S'],ssid:'WiFi name',pass:'Password',
host:'Home Assistant address (MQTT)',user:'User',forget:'Forget',saveRestart:'Save',
netNote:'With home WiFi: exact time, updates and Home Assistant. The {n} WiFi stays available.',
haNote:'Controls show up in Home Assistant by themselves (MQTT integration).',
kept:'unchanged',netOk:'Connected to',netNo:'No home WiFi',netTry:'Connecting to',mqttOk:'Connected',mqttNo:'Not connected',mqttNone:'Not set up',
restart:'{C} is restarting…',upd:'Update and repair',check:'Check for updates',install:'Install version ',upload:'Install an official .bin file',autN:'Your own creature: the eyes look straight ahead, no LED. Then set the rotation, the position and the eyelid shape under Option.',sigNo:'unsigned file. Get {F} from the GlowEyes GitHub page, version 1.12 or later.',ficLu:'Checking the file…',ficDeja:'already installed',sigCard:'this file is for another board.',
signed:'✓ Program signed by the workshop',unsigned:'Program origin not verified',autoU:'Automatic updates',autoH:'Installs new versions by itself, two days after finding them: at start-up, at night or with the eyes off. Your settings are kept.',autoOn:'✓ Automatic updates on',autoOff:'Automatic updates off',uptodate:'Up to date',avail:'New version',needNet:'Home WiFi is needed to look for updates.',
updating:'Updating, watch the progress on the eyes…',done:'Updated, restarting…',fail:'Failed: ',
scr:'Screen model',scrs:['Round board','Square board'],scrAuto:'automatic',ang:'Eye angle',angHint:'Face the character: its right eye is on the left, as shown here. Turn each disc until the line is level on the eye, green arrow up, then save.',angEye:['Left eye','Right eye'],angMir:'Mirror to the other',ang0:'Reset to 0°',angOff:'Turn the eyes on first to see the horizon line.',angSame:'Both eyes share the same picture: smoothest animation.',angDiff:'Different angles: the board draws two pictures, so motion is a little less smooth. Two mirrored angles (+20° and -20°) avoid this.',scrHint:'Look at the shape of the board behind the screen. If the eyelids close from the bottom up, pick the other one.',
ecT:'Low-power WiFi',ecH:'Worth trying if {c} restarts by itself once on your router: the radio draws less current. Shorter range.',dmT:'Latest starts',dmN:'normal restart',dmE:'plugged in or power cut',dmV:'voltage too low',dmX:'program crash',dmU:'button or USB port',dmS:'other',dmA:'after at least ',dmZ:'after less than 15 s',dmC:'Several power cuts in a short time: try another cable, then another charger, or turn on Low-power WiFi.',dgT:"Send a diagnostic",dgH:"For troubleshooting: this is exactly what will be sent. Not your WiFi, your address or the name of your creature.",dgGo:"Prepare a diagnostic",dgS:"Send",dgC:"Copy",dgOk:"Received. Give this code to the workshop: ",dgOff:"No internet here: copy the diagnostic and paste it into your message.",dgW:"Too many reports: try again in an hour.",dgF:"Sending is not open: copy the diagnostic and paste it into your message.",dgCo:"Diagnostic copied",dmQ:'The program crashed: a screenshot of this list helps the workshop fix it.',
paT:'GlowEyes WiFi always on',paOui:'The WiFi of {c} never switches off. Uses a little more power.',paDL:'Time before it switches off, with no phone connected (minutes)',paNon:'Off after {m} min without a phone: the app then goes through your router. To get it back, switch off, then on. It returns by itself if the router is lost.',paExt:'Stays on until {c} joins your router, so the power bank does not switch off.',paSeul:'Off after {m} min without a phone. After that, switch off, then on to get it back.',batExt:'On a power bank',batHint:'Keeps {c} awake, otherwise the power bank switches itself off.',batAsk:'{C} will restart to apply this setting. Continue?',ideeL:'An idea for an eye, a mood or an animation? Send it!',koLike:'☕ Buy me a coffee on Ko-fi',
lk:'First visit',lkQr:'A 6-digit code will show on the eyes. Only needed once per phone or computer.',lkType:'Type the code shown on the eyes.',lkShow:'Show the code',lkNew:'Show a new code',lkCode:'Wrong code',lkAlt:'Use the password',lkP:'Password of the {w} WiFi',lkGo:'Open',lkNo:'This is the WiFi created by the device, not your home WiFi. Lost the password? Switch it on 3 times in a row, less than 5 seconds each time: it shows on the eye.',lkBad:'Wrong password',lkOld:'QR code expired: show the code instead',lkWait:'Wait a moment, then try again',
prGo:'Reseller: my GlowEyes PRO account',c3N:'Your board is an ESP32-C3: GlowEyes+ works on it, but the animations are clearly less smooth than on a dual-core board such as the ESP32-S3. Try it before buying.',dlGo:'Try again',dlRe:(v,n,c,e,d)=>v+': attempt '+n+' was interrupted'+(c?', the device lost power. Check the cable and the charger.':e?' ('+e+').':'.')+(d>=0?' Next attempt '+(d<5?'now.':'in '+(d<90?d+' s.':Math.round(d/60)+' min.')):''),nf:'Something wrong?',rpGo:'Repair',rpH:'<b>Repair</b>: installs the latest version again and keeps your settings.<br>',rpOn:'Here we go: watch the progress on the eyes and keep it plugged in. Your settings are kept.',nfGo:'Reset to factory',nfH:'<b>Reset to factory</b>: installs the latest version again and erases every setting: name, colors, schedule, WiFi, Home Assistant. Your GlowEyes+ licence is kept.',nfHs:'No home WiFi: settings will be erased, nothing will be downloaded. Your GlowEyes+ licence is kept.',nfA:'Erase every setting and start over? This cannot be undone.',nfOn:'Here we go: watch the progress on the eyes and keep it plugged in. When it is done, a QR code appears on them: scan it with your camera to reconnect. If it fails, nothing is erased.',nfOs:'Settings erased. A QR code appears on the eyes: scan it with your camera to reconnect.',majTo:v=>'Updating to version '+v+': watch the progress on the eyes…',majOk:(a,b)=>'Update complete: '+a+' → '+b,dlN:['','GlowEyes+','GlowEyes PRO'],dlOn:v=>v+' is downloading to your device. Allow a minute and watch the progress on the eyes. Your settings stay.',dlNet:v=>'To download '+v+', first connect your device to your home WiFi, just above.',dlKo:(v,e)=>v+' could not be downloaded ('+e+'). The device will try again by itself.',pkMan2:'I have a GlowEyes PRO key',grpPk:'Add-on',pk:'GlowEyes+',pkOn:'✓ Unlocked on this device',pkOff:'Locked',pkTxt:'For a creature that was not designed for GlowEyes: angle, position and size of each eye, eyelid shape, special eyes (cat, dragon, robot…), eye background colour and moods, with sequences. One payment: for the life of this device, with every future improvement of the pack.',pkTxtOn:'Thank you! The key is stored in this device, even after a factory reset. Once a day it checks with 3DPrint My Idea that the license is active: only its number is sent.',pkNum:'Device number',pkCopy:'Copy',pkCopied:'Number copied',pkKey:'Your key',pkBuy:'Get GlowEyes+',es:'Try it for 30 minutes, free',esN:'One time only. The device downloads a trial version, giving its number to 3DPrint My Idea. It erases itself at the end, and your settings stay. Time only counts while the eyes are on.',esC:m=>`Trial running · ${m} min`,esT:'Try everything. When it ends, your settings stay in memory and come back as soon as you get the pack.',esF:'Trial finished',reN:['','License withdrawn','License moved to another device'],reT:'The pack is locked on this device and your settings are kept. A mistake? Contact 3DPrint My Idea with the number below.',esFT:'Your settings are safe: they come back as soon as you get the pack. For the life of this device, with every future improvement.',esL:'Later',esK:'Keep the pack',esGo:'30 minutes, enjoy!',trK:'I replaced my board',pkAtt:'You pay on 3dprintmyidea.fr. When you come back, GlowEyes+ unlocks by itself.',pkMan:'I already have a key',pkWeb:'Your phone has no internet access. Connect GlowEyes to your home WiFi and try again.',su:'Help GlowEyes?',suT:'At power-up, then once a day, GlowEyes can tell 3DPrint My Idea its version, board and creature. Never your name or your network.',suO:'OK',suN:'No thanks',suR:'Anonymised statistics',pkGo:'Unlock',pkBad:'This key does not match this device. Check that you copied all of it.',pkYes:'Unlocked, thank you!',
tu:'Position and size',tuSub:'Fit the gaze to your opening',tuHint:'The gaze stays still while you adjust: face the character and move the sliders until the eye sits right.',tuN:['Outer side ↔ nose','Up ↔ down','Iris size','Pupil size','Gaze range'],tu0:'Reset',vai:'Odd eyes',vaiH:"Another colour for the character's right eye.",rg:{chat:'Cat',dragon:'Dragon',chevre:'Goat',coeur:'Heart',etoile:'Star',hypnose:'Hypnosis',robot:'Robot',gecko:'Gecko',poulpe:'Octopus',givre:'Frost',lune:'Moon',braise:'Ember',galaxie:'Galaxy',flamme:'Flame',engrenage:'Gears',vampire:'Vampire',soif:'Bloodlust',fantome:'Ghost',zombie:'Zombie',loup:'Werewolf',sorciere:'Witch',cousu:'Stitched'},
sr:'Drawn eyebrows',srS:'Turn off if the creature already has its own',qr:'Hide the QR codes',qrS:'For a creature on public display. Three quick power-ups bring them back.',led:'LED light',ledS:'WS2812B, DIN wire on pin ',hum:'Mood',hu:{aucune:'Natural',fache:'Angry',triste:'Sad',joyeux:'Happy',endormi:'Sleepy',surpris:'Surprised',effraye:'Scared',mefiant:'Suspicious',curieux:'Curious',amoureux:'In love',etourdi:'Dizzy',auto:'Changing',sequence:'Sequence'},fond:'Eye background',fondN:['Original','White','Black','Red','Orange','Yellow','Green','Blue','Purple'],
seqTxt:'Steps play in a loop. The current one is outlined.',seqAdd:'+ Add a step',seqM:'Random order',seqH:'Mood',seqD:'Duration',
pa:'Eyelid shape',paSub:'To follow the opening of your creature',paHint:'The gaze stays still while you adjust. These eyelids stay in place with every mood.',paN:['Upper eyelid','Lower eyelid','Slope: outer side ↔ nose','Upper curve'],
moods:{calme:'Calm',normal:'Normal',vif:'Lively'}};
const EN={brun:'brown',noisette:'hazel',vert:'green',bleu:'blue',gris:'grey',violet:'violet',rose:'pink',or:'gold',personnalisée:'custom',
fixe:'steady',pulsation:'pulse',clignote:'blink',scintille:'flicker','arc-en-ciel':'rainbow'};
const nm=s=>FR?s:(EN[s]||s),cap=s=>s.charAt(0).toUpperCase()+s.slice(1);
// icônes (traits 24 x 24)
const IC={phone:'<rect x="7" y="2.5" width="10" height="19" rx="2.4"/><path d="M11 18.5h2"/>',share:'<path d="M12 14.5V3.5M8.3 7L12 3.3 15.7 7M8 10.5H5.5v10h13v-10H16"/>',
lock:'<rect x="5" y="11" width="14" height="9" rx="2.5"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/>',
turn:'<path d="M20 12a8 8 0 1 1-2.6-5.9L20 8.5M20 3.5v5h-5M8.5 12h7"/>',nose:'<circle cx="12" cy="12" r="4"/><path d="M12 2.5v2M12 19.5v2M2.5 12h2M19.5 12h2M5.3 5.3l1.4 1.4M17.3 17.3l1.4 1.4M5.3 18.7l1.4-1.4M17.3 6.7l1.4-1.4"/>',eye:'<path d="M2 12s3.6-7 10-7 10 7 10 7-3.6 7-10 7S2 12 2 12z"/><circle cx="12" cy="12" r="3"/>',
clock:'<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3.2 2"/>',
gear:'<path d="M4 7h9M17 7h3M4 17h3M11 17h9"/><circle cx="15" cy="7" r="2.2"/><circle cx="9" cy="17" r="2.2"/>',
sun:'<circle cx="12" cy="12" r="4"/><path d="M12 2.5v2M12 19.5v2M2.5 12h2M19.5 12h2M5.3 5.3l1.4 1.4M17.3 17.3l1.4 1.4M5.3 18.7l1.4-1.4M17.3 6.7l1.4-1.4"/>',
blink:'<path d="M3 11c2.6 3.2 5.6 4.8 9 4.8s6.4-1.6 9-4.8M6.2 14.6 4.6 17M12 15.8v2.8M17.8 14.6l1.6 2.4"/>',
wink:'<circle cx="12" cy="12" r="9"/><path d="M7.5 10.2c.8-.8 2-.8 2.8 0M15 9v2M8.3 14.6c1 1.3 2.3 2 3.7 2s2.7-.7 3.7-2"/>',
plus:'<path d="M12 5v14M5 12h14"/>',trash:'<path d="M4 7h16M10 11v6M14 11v6M6 7l1 13h10l1-13M9 7V4h6v3"/>',
globe:'<circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c2.6 2.6 3.8 5.6 3.8 9s-1.2 6.4-3.8 9c-2.6-2.6-3.8-5.6-3.8-9S9.4 5.6 12 3z"/>',
paw:'<circle cx="7" cy="9" r="1.8"/><circle cx="11" cy="5.6" r="1.8"/><circle cx="15.5" cy="6.4" r="1.8"/><circle cx="18" cy="10.6" r="1.8"/><path d="M8.6 18.4c-1.6-.4-1.8-2.6-.4-4.2 1.6-1.8 2.8-3.2 4.6-3.2s3.2 1.6 4.4 3.4c1 1.6.6 3.6-1 4-1.4.3-2.2-.6-3.6-.6s-2.4 1-4 .6z"/>',
dl:'<path d="M12 4v11M7 10.5l5 5 5-5M5 20h14"/>',file:'<path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h10a2 2 0 0 0 2-2V8z"/><path d="M14 3v5h5M12 11v6M9.5 14.5 12 17l2.5-2.5"/>',
wifi:'<path d="M2.5 9a14 14 0 0 1 19 0M5.5 12.5a9.5 9.5 0 0 1 13 0M8.6 15.8a5 5 0 0 1 6.8 0"/><circle cx="12" cy="19" r="1" fill="currentColor"/>',
search:'<circle cx="11" cy="11" r="6.5"/><path d="m16 16 4.5 4.5"/>',bat:'<rect x="3" y="7" width="16" height="10" rx="2.5"/><path d="M21.5 10.5v3M7 10.5v3M10.5 10.5v3"/>',
home:'<path d="M3.5 11 12 4l8.5 7M6 9.5V20h12V9.5"/><path d="M10 20v-5h4v5"/>',chev:'<path d="m9 6 6 6-6 6"/>',
pipette:'<path d="m14 6 4 4M4 20l1-4L15.5 5.5a2.1 2.1 0 0 1 3 3L8 19z"/>',
calme:'<path d="M3 13c3-3.5 6-3.5 9 0s6 3.5 9 0"/>',normal:'<path d="M3 13c2-5 4-5 6 0s4 5 6 0 4-5 6 0"/>',vif:'<path d="m3 14 3-6 3 8 3-10 3 10 3-8 3 6"/>'};
const svg=(n,c)=>`<svg class="i${c?' '+c:''}" viewBox="0 0 24 24">${IC[n]}</svg>`;
document.querySelectorAll('[data-i]').forEach(e=>e.innerHTML=svg(e.dataset.i));
document.querySelectorAll('[data-t]').forEach(e=>e.textContent=T[e.dataset.t]);
const NOSE=[[255,12,0],[255,90,0],[255,190,90],[0,220,40],[0,90,255],[255,0,140],[150,0,255]];
const TZ=[['Europe (Paris, Bruxelles, Berlin…)','CET-1CEST,M3.5.0,M10.5.0/3'],['UK, Ireland, Portugal','GMT0BST,M3.5.0/1,M10.5.0'],
['Europe East (Athens, Helsinki)','EET-2EEST,M3.5.0/3,M10.5.0/4'],['US / Canada Eastern','EST5EDT,M3.2.0,M11.1.0'],
['US / Canada Central','CST6CDT,M3.2.0,M11.1.0'],['US / Canada Mountain','MST7MDT,M3.2.0,M11.1.0'],['US / Canada Pacific','PST8PDT,M3.2.0,M11.1.0'],
['Australia East (Sydney)','AEST-10AEDT,M10.1.0,M4.1.0/3'],['Réunion','<+04>-4'],['Guadeloupe, Martinique','AST4'],
['Nouvelle-Calédonie','<+11>-11'],['Polynésie (Tahiti)','<-10>10'],['UTC','UTC0']];
const $=id=>document.getElementById(id);
let S=null,busy=0,PL=null,plDirty=false,CR=['',''],arcT=null;const K={},slide={},tmr={};
// demarrages : le plus récent d'abord ; la durée tenue avant chacun est celle du suivant dans la liste
function demarrages(){const d=S.demarrages||[],el=[1,9,14],pl=[4,5,6,7,15],n=r=>r==1||r==14?T.dmE:r==9?T.dmV:r==3?T.dmN:pl.includes(r)?T.dmX:r==11||r==2?T.dmU:T.dmS,h=s=>s<60?s+' s':s<3600?s/60+' min':s/3600+' h',v=d.slice(0,5);
$('dmB').style.display=d.length?'':'none';let c=0;$('dmL').innerHTML=v.map((x,i)=>{const p=d[i+1];if(p&&el.includes(x[0])&&p[1]<600)c++;return n(x[0])+(p?', '+(p[1]?T.dmA+h(p[1]):T.dmZ):'')}).join('<br>')+(c>2?`<br><b>${T.dmC}</b>`:'')+(v.some(x=>pl.includes(x[0]))?`<br><b>${T.dmQ}</b>`:'')}
const tx=s=>s.replace('{c}',CR[0]).replace('{C}',CR[1]).replace('{n}',S?(S.wifi||S.nom):'');
const hex=c=>'#'+c.map(v=>Math.round(v).toString(16).padStart(2,'0')).join('');
const rgb=h=>[1,3,5].map(i=>parseInt(h.substr(i,2),16));
const same=(a,b)=>a&&b&&a.every((v,i)=>Math.abs(v-b[i])<3);
const hm=m=>String(m/60|0).padStart(2,'0')+':'+String(m%60).padStart(2,'0');
const mn=s=>{const[h,m]=s.split(':');return(+h)*60+(+m)};
const Lc=c=>c.map(v=>Math.min(255,v*1.6+20)),Dc=c=>c.map(v=>v*.3+4);
function hue(h){const f=n=>{const k=(n+h*6)%6;return 255*(1-Math.max(0,Math.min(k,4-k,1)))};return[f(5),f(3),f(1)]}
function el(tag,cls,txt){const e=document.createElement(tag);if(cls)e.className=cls;if(txt!=null)e.textContent=txt;return e}
let toastT;function toast(m,bad){const t=$('toast');t.textContent=m;t.className='show'+(bad?' bad':'');clearTimeout(toastT);toastT=setTimeout(()=>t.className=bad?'bad':'',2600)}
function haptic(){if(navigator.vibrate)navigator.vibrate(8)}
// accès : HMAC-SHA256 du défi de l'appareil, car crypto.subtle n'existe pas en http ; le mot de passe ne quitte pas le téléphone
function sha(m){const K=[],H=[];let p=2,n=0;const fr=x=>(x-Math.floor(x))*4294967296|0;while(n<64){let ok=1;for(let i=2;i*i<=p;i++)if(p%i==0){ok=0;break}
if(ok){if(n<8)H[n]=fr(Math.sqrt(p));K[n++]=fr(Math.cbrt(p))}p++}
const L=m.length,N=(L+72)>>6<<4,W=new Int32Array(N);for(let i=0;i<L;i++)W[i>>2]|=m[i]<<24-i%4*8;W[L>>2]|=128<<24-L%4*8;W[N-1]=L*8;const r=(x,k)=>x>>>k|x<<32-k;
for(let o=0;o<N;o+=16){const w=new Int32Array(64);let[a,b,c,d,e,f,g,h]=H;for(let i=0;i<64;i++){if(i<16)w[i]=W[o+i];else{const x=w[i-15],y=w[i-2];w[i]=w[i-16]+(r(x,7)^r(x,18)^x>>>3)+w[i-7]+(r(y,17)^r(y,19)^y>>>10)|0}
const t=h+(r(e,6)^r(e,11)^r(e,25))+(e&f^~e&g)+K[i]+w[i]|0,u=(r(a,2)^r(a,13)^r(a,22))+(a&b^a&c^b&c)|0;h=g;g=f;f=e;e=d+t|0;d=c;c=b;b=a;a=t+u|0}
[a,b,c,d,e,f,g,h].forEach((v,i)=>H[i]=H[i]+v|0)}
return H.flatMap(v=>[v>>>24,v>>>16&255,v>>>8&255,v&255])}
function hmac(k,m){const e=s=>[...new TextEncoder().encode(s)];let c=e(k);if(c.length>64)c=sha(c);while(c.length<64)c.push(0);
return sha([...c.map(v=>v^92),...sha([...c.map(v=>v^54),...e(m)])]).map(v=>v.toString(16).padStart(2,'0')).join('')}
async function ouvrir(cle){for(let i=0;i<3;i++){const a=await(await fetch('/acces',{cache:'no-store'})).json();$('name').textContent=a.nom;
const s=(await fetch('/acces',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({defi:a.defi,rep:hmac(cle,a.defi)})})).status;if(s!=409)return s}return 409}
function verrou(){if(document.body.classList.contains('lock'))return;document.body.classList.remove('wait','offline');document.body.classList.add('lock');$('status').innerHTML=svg('lock');
fetch('/acces').then(r=>r.json()).then(a=>{$('name').textContent=a.nom;$('lkWifi').textContent=T.lkP.replace('{w}',a.wifi)}).catch(()=>{})}
async function essayer(cle,msg){$('ouvrir').disabled=true;try{const s=await ouvrir(cle);if(s==200){$('cle').value=$('code').value='';$('verrou').classList.remove('on');$('lkTxt').textContent=T.lkQr;$('voirCode').textContent=T.lkShow;$('toast').className='';document.body.classList.remove('lock');await load()}else{verrou();toast(s==429?T.lkWait:msg,1)}}
catch(e){toast(T.off,1)}$('ouvrir').disabled=false}
$('verrou').onsubmit=e=>{e.preventDefault();const c=$('cle').value.trim();if(c)essayer(c,T.lkBad)};
$('code').oninput=async()=>{const i=$('code');i.value=i.value.replace(/\D/g,'');if(i.value.length==6){await essayer(i.value,T.lkCode);i.value=''}};
$('voirCode').onclick=async()=>{$('verrou').classList.add('on');$('code').value='';$('code').focus();$('lkTxt').textContent=T.lkType;$('voirCode').textContent=T.lkNew;
try{if((await fetch('/acces/code',{method:'POST'})).status==429)toast(T.lkWait,1)}catch(e){toast(T.off,1)}};
// refusé : ce téléphone vient peut-être de faire la mise en service, il est alors reconnu tout seul ; sinon, cadenas
async function api(u,o){let r=await fetch(u,o);if(r.status==401&&(await fetch('/acces/accueil',{method:'POST'})).ok)r=await fetch(u,o);if(r.status==401){verrou();throw 401}return r}
async function post(p,o){busy++;haptic();try{const r=await api(p,{method:'POST',headers:{'Content-Type':'application/json'},body:o?JSON.stringify(o):''});
if(r.status==200&&(r.headers.get('Content-Type')||'').includes('json')){S=await r.json();draw()}}catch(e){if(e!=401)toast(T.off,1)}busy--}
function syncLang(){const l=FR?'fr':'en';if(S.langue!==l){S.langue=l;fetch('/langue',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({l})}).catch(()=>{})}}
let EDV;
async function load(){if(busy||document.body.classList.contains('lock'))return;try{const r=await api('/etat',{cache:'no-store'});S=await r.json();const v=S.version+S.pack.edition+S.pack.essai.prog+S.creature;if(EDV&&EDV!=v)return location.reload();EDV=v;document.body.classList.remove('wait','offline');draw();licence();suivi();syncClock();syncLang();hsMaj();relais()}
catch(e){if(e==401)return;document.body.classList.add('offline');$('status').innerHTML=`<span class="dot bad"></span>${T.off}`}}
// reconnue sur une adresse, la page se fait connaître une fois sur l'autre (nom.local / IP), si elle répond, puis revient ici
let doigt=0;addEventListener('pointerdown',()=>doigt=1);
async function relais(){const r=S.reseau;if(relais.f||!r||!r.connecte)return;relais.f=1;doigt=0;const nom=S.hote_local+'.local',ici=location.hostname;
if(ici!=r.ip&&ici!=nom||navigator.standalone||matchMedia('(display-mode: standalone)').matches)return;
try{if(localStorage.getItem('deux')==r.ip+nom)return;const u='http://'+(ici==nom?r.ip:nom)+'/acces/relais',c=new AbortController();setTimeout(()=>c.abort(),4000);
if(!(await fetch(u,{signal:c.signal,cache:'no-store'})).ok)return;const p=await fetch('/relais',{method:'POST'});if(p.status!=200)return;const k=await p.text();
if(busy||doigt)return;localStorage.setItem('deux',r.ip+nom);location.replace(u+'?c='+k)}catch(e){}}
let synced=false;
function syncClock(){if(synced)return;synced=true;const now=Math.floor(Date.now()/1000);
if(!S.prog.heure||Math.abs(S.prog.heure-now)>90)post('/heure',{t:now})}
// onglets
const TABS=['eye','nose','clock','gear'];let tab=+(localStorage.getItem('tab')||0);
TABS.forEach((n,i)=>{const b=el('button');b.innerHTML=svg(n)+`<span>${T.tabs[i]}</span>`;b.onclick=()=>show(i);$('nav').appendChild(b)});
function show(i){if(i!=3)['tuB','paB','angB'].forEach(k=>$(k).open=false);tab=i;document.body.classList.toggle('mini',i>1);localStorage.setItem('tab',i);document.querySelectorAll('.tab').forEach((t,k)=>t.classList.toggle('on',k==i));
document.querySelectorAll('nav button').forEach((b,k)=>b.classList.toggle('on',k==i));scrollTo({top:0,behavior:'smooth'})}
show(tab);
// couleur des yeux en direct (variables CSS --e0..--e2) : logo, aperçus des styles ; l'arc-en-ciel tourne ici aussi
function eyeVars(c){const r=document.documentElement.style;r.setProperty('--e0',hex(Lc(c)));r.setProperty('--e1',hex(c));r.setProperty('--e2',hex(Dc(c)))}
function eyeColor(y){clearInterval(arcT);arcT=null;
if(y.effect=='arc-en-ciel'){const f=()=>eyeVars(hue(Date.now()%20000/20000).map(v=>v*150/255));f();arcT=setInterval(f,90)}
else eyeVars([y.color.r,y.color.g,y.color.b])}
// « autre » : créature neutre dessinée ici ; ye = ses yeux
const autreT=ye=>`<g stroke="#fff" stroke-width="44" stroke-linejoin="round" fill="#fff"><path d="M205 330 150 96Q148 70 170 84L345 245M685 330 740 96Q742 70 720 84L545 245"/><path d="M445 215C690 215 830 375 830 560 830 760 670 860 445 860S60 760 60 560C60 375 200 215 445 215Z"/></g>
<path d="M205 330 150 96Q148 70 170 84L345 245ZM685 330 740 96Q742 70 720 84L545 245Z" fill="#f0c987"/><path d="M445 215C690 215 830 375 830 560 830 760 670 860 445 860S60 760 60 560C60 375 200 215 445 215Z" fill="#8a63d2"/><ellipse cx="445" cy="745" rx="235" ry="105" fill="#a786e6"/><path d="M345 720Q445 800 545 720" fill="none" stroke="#3c2370" stroke-width="22" stroke-linecap="round"/>${ye}`;
// logo : la tête de la créature, ses yeux (et son nez) en direct ; un toucher la fait cligner
const eyeA=(x,y)=>`<circle cx="${x}" cy="${y}" r="56" fill="#fff"/>`+eyeR(x,y).replaceAll('r="54"','r="44"').replaceAll('r="25"','r="21"').replace('#fdeac3','#7a55c0');
function eyeR(x,y){return`<circle cx="${x}" cy="${y}" r="54" fill="url(#ir)" stroke="var(--e2)" stroke-width="5"/><circle cx="${x}" cy="${y}" r="25" fill="#0a0a12"/>
<circle cx="${x-17}" cy="${y-20}" r="15" fill="#fff"/><circle cx="${x+19}" cy="${y+22}" r="7" fill="#fff" opacity=".9"/>
<ellipse class="lid" cx="${x}" cy="${y}" rx="60" ry="60" fill="#fdeac3"/>`}
function eyeL(x,y,m){return`<g transform="translate(${x} ${y}) scale(${m*.87} 1.06)"><circle r="54" fill="url(#ir)" stroke="var(--e2)" stroke-width="5"/><circle r="33" fill="#0a0a12"/>
<ellipse cx="-21" cy="-21" rx="13" ry="17" fill="#fff" transform="rotate(-20 -21 -21)"/><circle cx="22" cy="-19" r="9.5" fill="#fff"/>
<g class="lid"><ellipse rx="61" ry="61" fill="#fff"/><path d="M-50 24Q0 58 50 24" fill="none" stroke="#6c3a1c" stroke-width="11" stroke-linecap="round"/></g></g>`}
function logo(c){const g=$('logo'),L=c=='lapin';g.setAttribute('viewBox',L?'0 0 914 1065':'0 0 890 931');
g.innerHTML=`<defs><radialGradient id="ir"><stop offset="0" style="stop-color:var(--e0)"/><stop offset=".55" style="stop-color:var(--e1)"/><stop offset="1" style="stop-color:var(--e2)"/></radialGradient><radialGradient id="glow"><stop offset="0" style="stop-color:var(--nose)" stop-opacity=".9"/><stop offset="1" style="stop-color:var(--nose)" stop-opacity="0"/></radialGradient><radialGradient id="nzr" cx=".38" cy=".3" r=".75"><stop offset="0" stop-color="#fff" stop-opacity=".45"/><stop offset=".45" stop-color="#fff" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity=".35"/></radialGradient></defs>`+
(c=='autre'?autreT(`<g class="eyes" transform="translate(-265 -345) scale(1.58)">${eyeA(357,555)+eyeA(541,555)}</g>`):L?`<image href="/lapin.webp" width="914" height="1065"/><g class="eyes">${eyeL(274,672,1)+eyeL(639,672,-1)}</g>`
:`<image href="/renne.webp" width="890" height="931"/>
<circle cx="449" cy="653" r="160" fill="url(#glow)" class="ng"/><ellipse cx="449" cy="653" rx="88" ry="59" fill="var(--nosef)"/>
<ellipse cx="449" cy="653" rx="88" ry="59" fill="url(#nzr)"/><ellipse cx="420" cy="626" rx="28" ry="13" fill="#fff" opacity=".75" transform="rotate(-12 420 626)"/>
<g class="eyes">${eyeR(317,562)+eyeR(583,563)}</g>`);g.onclick=()=>{g.classList.remove('blink');void g.offsetWidth;g.classList.add('blink');post('/cligner')}}
// aperçus des trois styles, dans la couleur des yeux
function preview(k,i){const p='p'+i,cl=`<clipPath id="${p}c"><circle cx="30" cy="30" r="28"/></clipPath>`,
st=o=>`<stop offset="${o[0]}" style="stop-color:${o[1]}"/>`;
if(k=='manga')return`<svg viewBox="0 0 60 60"><defs>${cl}<linearGradient id="${p}" x2="0" y2="1">${[[0,'var(--e2)'],[.5,'var(--e1)'],[1,'var(--e0)']].map(st).join('')}</linearGradient></defs>
<g clip-path="url(#${p}c)"><rect width="60" height="60" fill="#faf8f4"/><ellipse cx="28" cy="35" rx="15.5" ry="19" fill="#0003"/><ellipse cx="28" cy="35" rx="14.5" ry="18" fill="url(#${p})"/>
<ellipse cx="28" cy="36" rx="6" ry="7.5" fill="#100a0e"/><ellipse cx="34" cy="27" rx="5.2" ry="4.2" fill="#fff"/><circle cx="22" cy="43" r="2" fill="#fff"/>
<path d="M0 0h60v14C46 8 14 8 0 14z" fill="var(--skin)"/><path d="M2 15C16 8 44 8 58 15" fill="none" stroke="#281a1e" stroke-width="4" stroke-linecap="round"/></g></svg>`;
if(k=='chibi')return`<svg viewBox="0 0 60 60"><defs>${cl}<linearGradient id="${p}" x2="0" y2="1">${[[0,'#0a080e'],[.45,'#120e18'],[1,'var(--e0)']].map(st).join('')}</linearGradient></defs>
<g clip-path="url(#${p}c)"><rect width="60" height="60" fill="#14101a"/><ellipse cx="29" cy="31" rx="21" ry="23" fill="url(#${p})"/>
<ellipse cx="36" cy="22" rx="6.5" ry="5.2" fill="#fff"/><circle cx="22" cy="40" r="2.6" fill="#fff"/>
<path d="M21 15l1.1 3 3 1.1-3 1.1-1.1 3-1.1-3-3-1.1 3-1.1z" fill="#fff"/><path d="M0 0h60v9C46 4 14 4 0 9z" fill="var(--skin)"/></g></svg>`;
return`<svg viewBox="0 0 60 60"><defs>${cl}<radialGradient id="${p}">${[[.28,'var(--e0)'],[.62,'var(--e1)'],[1,'var(--e2)']].map(st).join('')}</radialGradient>
<radialGradient id="${p}w" cx=".45" cy=".4"><stop offset=".6" stop-color="#f6f1e8"/><stop offset="1" stop-color="#c8b8a6"/></radialGradient></defs>
<g clip-path="url(#${p}c)"><rect width="60" height="60" fill="url(#${p}w)"/><circle cx="27" cy="32" r="15" fill="url(#${p})"/><circle cx="27" cy="32" r="6.3" fill="#0a0a12"/>
<circle cx="32" cy="26.5" r="2.8" fill="#fff" opacity=".9"/><path d="M0 0h60v17C46 10 14 10 0 17z" fill="var(--skin)"/></g></svg>`}
// couleur qui va avec un regard : mise en le choisissant, l'ancienne revient en le quittant (sauf si elle a été changée entre-temps)
const RC={gecko:[150,168,40],poulpe:[30,128,140],givre:[96,170,222],lune:[104,88,170],braise:[255,110,20],galaxie:[110,70,235],flamme:[255,130,20],engrenage:[210,96,18],vampire:[235,20,16],soif:[214,10,18],fantome:[60,175,240],zombie:[150,170,140],loup:[226,132,10],sorciere:[60,200,30],cousu:[96,200,64]};
async function rgCoul(k){const y=S.yeux,yc=[y.color.r,y.color.g,y.color.b],av=RC[S.anim.style?'':S.pack.regards[S.pack.oeil-1]],perso=y.effect=='personnalisée',tel=av&&perso&&hex(yc)==hex(av);
const c=RC[k],o=c=>({color:{r:c[0],g:c[1],b:c[2]}});if(c){if(!tel)mem('cAv',JSON.stringify(perso?o(yc):{effect:y.effect}));await post('/yeux',o(c))}
else if(tel){const v=mem('cAv');mem('cAv',null);await post('/yeux',v?JSON.parse(v):{effect:S.teintes[0].n})}}
// aperçus des regards du pack, dans la couleur des yeux
function regard(k){const c='q'+k,P={chat:'<path d="M30 9Q38 30 30 51 22 30 30 9z"/>',dragon:'<path d="M30 8q4 6 2 11t3 6-2 5 2 5-3 6-2 11q-4-6-2-11t-3-6 2-5-2-5 3-6 2-11z"/>',chevre:'<rect x="15" y="24" width="30" height="12" rx="4"/>',
coeur:'<path d="M30 45C15 34 15 27 17 23c3-6 10-5 13 1 3-6 10-7 13-1 2 4 2 11-13 22z"/>',etoile:'<path d="M30 14l4.7 10.2 11.1 1.3-8.2 7.6 2.2 11-9.8-5.5-9.8 5.5 2.2-11-8.2-7.6 11.1-1.3z"/>',
gecko:'<path d="M30 7v46" stroke="#05060c" stroke-width="2"/><circle cx="30" cy="14" r="2.6"/><circle cx="30" cy="24" r="3.8"/><circle cx="30" cy="36" r="3.8"/><circle cx="30" cy="46" r="2.6"/>',poulpe:'<path d="M12 32c3-3 5-10 9-9s5 12 9 12 5-11 9-12 6 6 9 9" fill="none" stroke="#05060c" stroke-width="7" stroke-linecap="round"/>'}[k];
let g='';if(k=='robot'){for(let y=0;y<7;y++)for(let x=0;x<7;x++){const o=x>0&&x<6&&!((x==1||x==5)&&(y==0||y==6));g+=`<rect x="${10.5+x*5.7}" y="${10.5+y*5.7}" width="4.6" height="4.6" rx="1.4" fill="var(--e0)" opacity="${o?1:.12}"/>`}g='<rect width="60" height="60" fill="#05060c"/>'+g}
else if(k=='braise')g='<rect width="60" height="60" fill="#1c0d0c"/><path d="M4 22l14 3 8-9-2-14M18 25l-3 15-13 4M15 40l13 10 2 10M28 50l15-6 15 8M43 44l2-15 13-4M45 29L35 17l6-15" fill="none" stroke="var(--e0)" stroke-width="2.500"/><circle cx="30" cy="31" r="7.500" fill="#05060c"/>';
else if(k=='galaxie')g='<rect width="60" height="60" fill="#080615"/><path d="M30 30c4-4 10 0 8 7s-14 10-21 3M30 30c-4 4-10 0-8-7s14-10 21-3" fill="none" stroke="var(--e0)" stroke-width="4" stroke-linecap="round"/><circle cx="30" cy="30" r="3.500" fill="#fff"/>'+[[14,14],[47,12],[50,40],[12,46],[32,8],[36,53]].map(p=>`<circle cx="${p[0]}" cy="${p[1]}" r="1" fill="#fff"/>`).join('');
else if(k=='flamme')g='<rect width="60" height="60" fill="#0c060a"/><path d="M31 10c1 9 11 15 11 26a12 12 0 0 1-24 0c0-10 11-15 13-26z" fill="var(--e1)"/><path d="M30 25c1 5 6 8 6 14a6 6 0 0 1-12 0c0-6 5-9 6-14z" fill="#fff" opacity=".85"/>';
else if(k=='engrenage')g='<rect width="60" height="60" fill="#191515"/><circle cx="30" cy="30" r="17" fill="none" stroke="#d09a44" stroke-width="5" stroke-dasharray="4.450 4.450"/><circle cx="30" cy="30" r="13" fill="var(--e1)" stroke="#d09a44" stroke-width="4"/><circle cx="30" cy="30" r="5" fill="#05060c"/>';
else if(k=='givre')g=`<rect width="60" height="60" fill="var(--e1)"/><path d="M3 18l9 3M8 11l1 9M57 20l-9 3M51 12l0 9M20 58l3-8M15 50l8 1M44 57l-4-7M46 49l-7 1" stroke="#eaf6ff" stroke-width="1.800" stroke-linecap="round"/><circle cx="30" cy="30" r="16" fill="#0a1a3c" stroke="#d8f0ff" stroke-width="1.500"/><g stroke="#f2faff" stroke-width="2" stroke-linecap="round" fill="none">${[0,60,120,180,240,300].map(a=>`<path transform="rotate(${a} 30 30)" d="M30 30V17M27 19l3 3 3-3"/>`).join('')}</g>`;
else if(k=='lune')g='<rect width="60" height="60" fill="#0b0a22"/><circle cx="12" cy="42" r="14" fill="var(--e0)" opacity=".35"/><circle cx="50" cy="16" r="13" fill="var(--e0)" opacity=".3"/><circle cx="30" cy="30" r="15" fill="#23264e"/><path d="M34 15.500a15 15 0 1 0 0 29 19 19 0 0 0 0-29z" fill="#fff0cc"/><g fill="#c9b98f"><circle cx="23" cy="26" r="2.500"/><circle cx="28" cy="36" r="2"/><circle cx="31" cy="23" r="1.300"/></g>'+[[14,14],[48,42],[52,28],[24,52],[40,8]].map(p=>`<circle cx="${p[0]}" cy="${p[1]}" r="1" fill="#fff"/>`).join('');
else if(k=='fantome')g='<rect width="60" height="60" fill="#050812"/><path d="M14 38c-3-12 4-14 5-25 5 4 5 8 6 11 1-7 5-11 5-20 6 7 5 14 6 19 2-4 5-6 6-11 5 9 7 15 4 26z" fill="var(--e0)"/><circle cx="30" cy="34" r="15" fill="#f4fbff" stroke="var(--e1)" stroke-width="2.500"/><circle cx="30" cy="34" r="4.500" fill="#08182c"/><circle cx="30" cy="34" r="1.300" fill="#fff"/>';
else if(k=='zombie')g='<rect width="60" height="60" fill="#ccc084"/><path d="M2 20l9 5 3 4M6 48l8-6 2-4M23 2l1 9M46 5l-5 8M58 26l-10 2M54 48l-8-5M28 58l1-9" fill="none" stroke="#94161a" stroke-width="1.700"/><circle cx="30" cy="30" r="16" fill="#c4cdb8" stroke="var(--e1)" stroke-width="3"/><path d="M30 24l4 2 3 4-3 5-5 1-5-3 0-6z" fill="#2a3230"/>';
else if(k=='loup')g='<rect width="60" height="60" fill="#1a0f08"/><g stroke="#6a452a" stroke-width="1.600">'+Array.from({length:24},(_,i)=>`<path transform="rotate(${i*15} 30 30)" d="M30 1l1.500 9"/>`).join('')+'</g><circle cx="30" cy="30" r="21" fill="var(--e1)"/><circle cx="30" cy="30" r="14" fill="var(--e0)"/><circle cx="30" cy="30" r="9" fill="#05060c"/><circle cx="32.500" cy="27.500" r="3.800" fill="#fff3cf"/>';
else if(k=='sorciere')g='<rect width="60" height="60" fill="#3c0f66"/><circle cx="12" cy="14" r="12" fill="#7a2cc0" opacity=".6"/><circle cx="50" cy="46" r="13" fill="#7a2cc0" opacity=".6"/><path d="M30 9c10-1 13 6 19 12s2 14-2 21-13 7-21 7-14-6-15-14 0-13 5-18 8-7 14-8z" fill="var(--e0)"/><path d="M30 18q6 12 0 24-6-12 0-24z" fill="#0e0414"/><g fill="none" stroke="#efffc8" stroke-width="1.200"><circle cx="19" cy="34" r="3.500"/><circle cx="41" cy="25" r="3"/><circle cx="40" cy="38" r="2"/><circle cx="21" cy="23" r="1.800"/></g>';
else if(k=='cousu')g='<rect width="60" height="60" fill="#96a676"/><path d="M46 0h14v60H28z" fill="#d6c4a8"/><circle cx="30" cy="30" r="19" fill="var(--e0)"/><path d="M42.500 15.500A19 19 0 0 1 31 49z" fill="#5496ff"/><circle cx="30" cy="30" r="6.500" fill="#05060c"/><path d="M46 2L28 58" stroke="#2a1210" stroke-width="1.500"/><path d="M39 9l8 2.500M36 18l8 2.500M30 42l-0 0M29 41l8 2.500M26 50l8 2.500" stroke="#160c0c" stroke-width="2.500"/><path d="M12 22l6 3-2 4 7 1" fill="none" stroke="#eafaff" stroke-width="1.500"/>';
else if(k=='vampire')g='<rect width="60" height="60" fill="#0c0508"/><path d="M3 20l10 3 5 4M8 46l8-5 4-1M22 4l3 8 1 6M46 5l-5 8-2 5M58 24l-9 2-6 2M55 46l-9-5-4-1M30 58l1-9-1-5" fill="none" stroke="var(--e1)" stroke-width="1.800"/><circle cx="30" cy="30" r="15" fill="var(--e0)"/><circle cx="30" cy="30" r="8" fill="#ffd27a" opacity=".8"/><path d="M30 18q5.500 12 0 24-5.500-12 0-24z" fill="#05060c"/>';
else if(k=='soif')g='<rect width="60" height="60" fill="#e4d0c2"/><path d="M2 22l8 3M5 45l8-4M24 2l2 8M48 7l-5 6M59 34l-8-1M46 55l-4-7M22 58l2-8" fill="none" stroke="#b20e14" stroke-width="1.500"/><circle cx="30" cy="30" r="21" fill="#d6981e" stroke="#2a1604" stroke-width="2"/><path d="M30 14l4 4 7-1 1 7 5 5-5 6 0 7-7 0-5 5-5-5-7 0-1-7-4-5 5-5 0-7 7 0z" fill="var(--e0)"/><circle cx="30" cy="30" r="4.500" fill="#05060c"/>';
else if(k=='hypnose')g='<rect width="60" height="60" fill="#0b0a12"/>'+[24,16,8].map(r=>`<circle cx="30" cy="30" r="${r}" fill="none" stroke="var(--e0)" stroke-width="4"/>`).join('');
else g=`<radialGradient id="${c}"><stop offset=".2" style="stop-color:var(--e0)"/><stop offset=".65" style="stop-color:var(--e1)"/><stop offset="1" style="stop-color:var(--e2)"/></radialGradient><rect width="60" height="60" fill="${k=='dragon'||k=='chevre'?'var(--e2)':'#f2ebe0'}"/><circle cx="30" cy="30" r="26" fill="url(#${c})"/><g fill="#05060c">${P}</g><ellipse cx="37" cy="19" rx="4" ry="3" fill="#fff"/>`;
return`<svg viewBox="0 0 60 60"><clipPath id="${c}c"><circle cx="30" cy="30" r="28"/></clipPath><g clip-path="url(#${c}c)">${g}</g></svg>`}
// aperçus des humeurs : les deux yeux, avec les mêmes paupières que l'appareil (haut, bas, pente, arrondi)
const HU={aucune:[2,0,0,0,7],fache:[8,3,8,1,7],triste:[7,1,-8,1,8],joyeux:[1,7,0,4,8],endormi:[12,2,-1,0,7],surpris:[-3,-2,0,0,4],effraye:[-3,-2,-3,0,3],mefiant:[9,7,2,1,6],curieux:[5,2,0,3,7]};
function humeur(k){if(k=='auto')return`<svg viewBox="0 0 60 60" fill="none" stroke="var(--acc2)" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"><path d="M14 27a17 17 0 0 1 30-7M46 33a17 17 0 0 1-30 7M45 10v11H34M15 50V39h11"/></svg>`;
if(k=='sequence')return`<svg viewBox="0 0 60 60" fill="none" stroke="var(--acc2)" stroke-width="4" stroke-linecap="round"><path d="M26 17h22M26 30h22M26 43h22"/><path d="M13 17h.1M13 30h.1M13 43h.1" stroke-width="8"/></svg>`;
if(k=='amoureux'||k=='etourdi')return`<svg viewBox="0 0 60 60">`+[16,44].map(x=>`<circle cx="${x}" cy="30" r="13" fill="#f6f1e8"/>`+(k=='amoureux'?`<path d="M${x} 38c-7-5-8-8-7-11 1-3 5-3 7 0 2-3 6-3 7 0 1 3 0 6-7 11z" fill="#ff3e78"/>`:`<path d="M${x} 30c0-3 4-3 4 1s-7 5-8-1 8-9 11-2-3 12-9 10" fill="none" stroke="#28202a" stroke-width="2.2" stroke-linecap="round"/>`)).join('')+'</svg>';
const[h,b,p,a,r]=HU[k],o=[[16,1],[44,-1]].map(([x,s],i)=>{const c='h'+k+i,y=17+h+(k=='curieux'?(i?6:-5):0),l=y-s*p,e=y+s*p;
return`<clipPath id="${c}"><circle cx="${x}" cy="30" r="13"/></clipPath><g clip-path="url(#${c})"><rect x="${x-13}" y="17" width="26" height="26" fill="#f6f1e8"/><circle cx="${x}" cy="31" r="${r}" fill="var(--e1)"/><circle cx="${x}" cy="31" r="${r*.55}" fill="#0a0a12"/><circle cx="${x+2}" cy="28.5" r="1.7" fill="#fff"/>
<path d="M${x-14} ${l}Q${x} ${y-a*3} ${x+14} ${e}V14H${x-14}zM${x-14} ${44-b+a}Q${x} ${44-b-a*2} ${x+14} ${44-b+a}V48H${x-14}z" fill="var(--skin)"/></g>`}).join('');return`<svg viewBox="0 0 60 60">${o}</svg>`}
function tile(box,cls,style,lab,on,click){const b=el('button','tile'+(on?' on':''));const s=el('span','sw '+cls);if(style)s.style.cssText=style;b.appendChild(s);
b.appendChild(el('small','',lab));b.onclick=()=>{box.querySelectorAll('.tile').forEach(t=>t.classList.remove('on'));b.classList.add('on');click()};box.appendChild(b);return s}
function irisCss(c){return`--c1:${hex(Lc(c))};--c2:${hex(c)};--c3:${hex(Dc(c))}`}
function picker(box,cur,on,cls,cb){const l=el('label','tile'+(on?' on':''));const s=el('span','sw '+cls);
if(cls=='iris')s.style.cssText=irisCss(on?cur:[110,108,140]);else{s.style.background=on?hex(cur):'#3a3858';s.style.setProperty('--g',hex(cur))}
const bd=el('i','badge');bd.innerHTML=svg('pipette');s.appendChild(bd);l.appendChild(s);l.appendChild(el('small','',T.custom));
const i=document.createElement('input');i.type='color';i.value=hex(cur);i.onchange=()=>cb(rgb(i.value));l.appendChild(i);box.appendChild(l)}
const FONDS=[0,[255,255,255],[0,0,0],[200,20,20],[255,130,20],[255,215,60],[70,190,70],[50,120,230],[140,60,200]];
const LIDS=[[255,255,255],[240,220,190],[205,182,167],[176,116,66],[96,60,38],[128,128,132],[22,20,22],[240,150,170]];
// icône sur l'écran d'accueil : étapes selon le téléphone, et la bonne adresse à ouvrir d'abord ; cachée si l'appli est déjà ouverte par son icône
let hsOs=-1;function hsDraw(){const seul=navigator.standalone||matchMedia('(display-mode: standalone)').matches;$('hs').style.display=seul?'none':'';if(seul)return;
const u=navigator.userAgent,ios=/iPhone|iPad|iPod/.test(u)||/Mac/.test(u)&&navigator.maxTouchPoints>1,and=/Android/.test(u);if(hsOs<0)hsOs=and||!ios?1:0;
const r=S.reseau||{},h=location.hostname,n=S.hote_local+'.local',a=h!=n&&r.connecte?T.hsIp+`<a href="http://${n}">http://${n}</a>`:h!=n?tx(T.hsPa):'';
$('hsPre').innerHTML=(ios||and?'':T.hsPc+(a?'<br>':''))+a;
document.querySelectorAll('#hsOs button').forEach((b,i)=>{b.classList.toggle('on',i==hsOs);b.onclick=()=>{hsOs=i;hsDraw()}});
$('hsSteps').innerHTML=(hsOs?T.hsAnd:T.hsIos).map(x=>`<li>${x.replace('{s}',svg('share'))}</li>`).join('');$('hsNote').innerHTML=hsOs?T.hsNoteA:T.hsNoteI}
let hsK='';function hsMaj(){const k=S.hote_local+S.reseau.connecte;if(k!=hsK){hsK=k;hsDraw()}}   // redessinée seulement si l'adresse change
function fill(e){e.style.setProperty('--p',(e.value-e.min)*100/(e.max-e.min)+'%')}
// choix de la créature : une tête par créature, prise en compte à l'enregistrement
let pick='';function creas(){const box=$('crea');box.innerHTML='';(S.creatures||[]).filter(k=>k!='autre').concat('autre').forEach(k=>{const b=el('button',k==pick?'on':'');
const f=k=='autre'&&!S.pack.ok;b.innerHTML=(k=='autre'?`<svg viewBox="0 40 890 860">${autreT([300,590].map(x=>`<circle cx="${x}" cy="530" r="88" fill="#fff"/><circle cx="${x}" cy="530" r="56" fill="#38b6a0"/><circle cx="${x}" cy="530" r="30" fill="#0a0a12"/><circle cx="${x-20}" cy="508" r="15" fill="#fff"/>`).join(''))}</svg>`:`<img src="/${k}.webp" alt="">`)+`<span>${T.crs[k]||k}</span>`+(f?`<i class="ca">${svg('lock')}</i>`:'');
b.onclick=()=>{if(f){versPack();return}pick=k;creas()};box.appendChild(b)});$('autN').style.display=pick=='autre'?'':'none'}
function draw(){
if(!K.cr){K.cr=1;const c=S.creature||'renne';document.body.classList.add(c);CR=[S.nom,S.nom];pick=c;creas();
$('nomIn').value=S.nom;logo(c);$('name').textContent=S.nom;document.title=S.nom;document.querySelectorAll('meta[name$="-title"],meta[name=application-name]').forEach(m=>m.content=S.nom);
$('whoSub').textContent=(T.crs[c]||c)+' · '+S.nom;$('langSub').textContent=FR?'Français':'English';
$('netNote').textContent=tx(T.netNote);$('batHint').textContent=tx(T.batHint)}
const y=S.yeux,yc=[y.color.r,y.color.g,y.color.b],yOn=y.state=='ON';
let st=`<span class="dot ok"></span>${T.on}`;
if(S.batterie){const v=S.batterie/1000,p=Math.max(0,Math.min(100,Math.round((v-3.3)/.9*100)));st+=` · <span class="batt"><i><u style="width:${p}%"></u></i><b>${v.toFixed(2)} V</b></span>`}
$('status').innerHTML=st;
if(K.ec!==(K.ec=y.effect+hex(yc)))eyeColor(y);
// yeux
const rgOn=S.anim.style?0:S.pack.oeil;
$('eyesOn').checked=yOn;$('eyesBody').classList.toggle('off',!yOn);$('eyesActs').classList.toggle('body',1);$('eyesActs').classList.toggle('off',!yOn);
$('eyesSub').textContent=(yOn?T.lit:T.unlit)+' · '+(rgOn?T.rg[S.pack.regards[rgOn-1]]:T.stl[S.anim.style_nom]||S.anim.style_nom);
$('tintName').textContent=y.effect=='arc-en-ciel'?T.rainbow:cap(nm(y.effect));
const tb=$('tints');if(K.t!==(K.t=y.effect+(y.effect=='personnalisée'?hex(yc):''))){tb.innerHTML='';
S.teintes.forEach(t=>tile(tb,'iris',irisCss(t.c),cap(nm(t.n)),y.effect==t.n,()=>post('/yeux',{effect:t.n})));
tile(tb,'arc','',T.rainbow,y.effect=='arc-en-ciel',()=>post('/yeux',{effect:'arc-en-ciel'}));
picker(tb,yc,y.effect=='personnalisée','iris',c=>post('/yeux',{color:{r:c[0],g:c[1],b:c[2]}}))}
const sb=$('styles');if(K.s!==(K.s=S.anim.style+'.'+rgOn+S.pack.ok)){sb.innerHTML='';
(S.styles||[]).forEach((k,i)=>{const b=el('button',S.anim.style==i&&!rgOn?'on':'');b.innerHTML=preview(k,i)+`<span>${T.stl[k]||k}</span>`;
b.onclick=()=>{sb.querySelectorAll('button').forEach(x=>x.classList.remove('on'));b.classList.add('on');rgCoul('').then(()=>post('/anim',{style:i}))};sb.appendChild(b)});
S.pack.regards.forEach((k,i)=>{const b=el('button',rgOn==i+1?'on':'');b.innerHTML=regard(k)+`<span>${T.rg[k]||k}</span>`+(S.pack.ok?'':`<i class="ca">${svg('lock')}</i>`);
b.onclick=()=>{if(!S.pack.ok){versPack();return}
sb.querySelectorAll('button').forEach(x=>x.classList.remove('on'));b.classList.add('on');rgCoul(k).then(()=>post('/pack',{oeil:i+1,garder:true,etat:true}))};sb.appendChild(b)})}
// fond de l'œil (pack) : celui du regard, ou une couleur au choix
const fb=$('fonds'),fz=rgOn&&['givre','lune','braise','galaxie','flamme','vampire','fantome','loup','sorciere','cousu'].includes(S.pack.regards[rgOn-1])?'none':'';fb.style.display=fb.previousElementSibling.style.display=fz;const fo=S.pack.fond,fh=fo?hex([fo.r,fo.g,fo.b]):'';if(K.f!==(K.f=fh+S.pack.ok)){fb.innerHTML='';const n=fo?FONDS.findIndex(c=>c&&hex(c)==fh):0,go=c=>S.pack.ok?post('/pack',{fond:c?{r:c[0],g:c[1],b:c[2]}:false,garder:true,etat:true}):versPack();
FONDS.forEach((c,i)=>{const s=tile(fb,'','background:'+(c?hex(c):'linear-gradient(135deg,#fff 50%,var(--e1) 50%)'),T.fondN[i],n==i,()=>go(c));if(!S.pack.ok&&i){s.style.opacity=.55;s.innerHTML=svg('lock')}});
if(S.pack.ok)picker(fb,fo?[fo.r,fo.g,fo.b]:[255,255,255],n<0,'',go);$('fondName').textContent=n<0?T.custom:T.fondN[n]}
// paupières : à la couleur du filament autour de l'œil
const lb=$('lids'),lc=S.anim.paupiere,l=lc&&[lc.r,lc.g,lc.b];if(l&&K.l!==(K.l=hex(l)+S.anim.paupiere_origine)){lb.innerHTML='';let on=S.anim.paupiere_origine?0:-1;const P=[S.anim.paupiere_creature,...LIDS];
if(on)LIDS.forEach((c,i)=>{if(hex(c)==hex(l))on=i+1});
P.forEach((c,i)=>tile(lb,'','background:'+hex(c),T.lidN[i],on==i,()=>post('/anim',{paupiere:i?{r:c[0],g:c[1],b:c[2]}:'origine'})));
picker(lb,l,on<0,'',c=>post('/anim',{paupiere:{r:c[0],g:c[1],b:c[2]}}));$('lidName').textContent=on<0?T.custom:T.lidN[on];on?document.body.style.setProperty('--skin',hex(l)):document.body.style.removeProperty('--skin')}
const mb=$('moods'),a=S.anim;if(K.m!==(K.m=a.caractere_nom)){mb.innerHTML='';
['calme','normal','vif'].forEach((m,i)=>{const b=el('button',a.caractere==i?'on':'');b.innerHTML=svg(m)+T.moods[m];
b.onclick=()=>{mb.querySelectorAll('button').forEach(x=>x.classList.remove('on'));b.classList.add('on');post('/anim',{caractere:i})};mb.appendChild(b)})}
const hb=$('hums'),hv=S.pack.humeur;drawSeq();$('humName').textContent=T.hu[S.pack.humeurs[hv]]+(hv>S.pack.humeurs.length-3?' · '+T.hu[S.pack.humeurs[S.pack.cours]]:'');if(K.h!==(K.h=hv+'.'+S.pack.ok)){hb.innerHTML='';
S.pack.humeurs.forEach((k,i)=>{const b=el('button',hv==i?'on':'');b.innerHTML=humeur(k)+`<span>${T.hu[k]||k}</span>`+(S.pack.ok||!i?'':`<i class="ca">${svg('lock')}</i>`);
b.onclick=()=>{if(!S.pack.ok){if(i)versPack();return}hb.querySelectorAll('button').forEach(x=>x.classList.remove('on'));b.classList.add('on');post('/pack',{humeur:i,garder:true,etat:true})};hb.appendChild(b)})}
for(const[id,v]of[['eyesLum',y.brightness]]){const e=$(id);if(!slide[id]){e.value=v;fill(e)}$(id+'V').textContent=Math.round(e.value/2.55)+' %'}
$('ideeL').href=BOUT+'/gloweyes/idees/?l='+(FR?'fr':'en')+'&v='+S.version+'&c='+S.carte;drawNose();drawProg();drawNet();drawUpd();$('foot').textContent=`GlowEyes${['','+',' PRO'][S.pack.edition]}${S.pack.essai.prog?(FR?' essai':' trial'):''} ${S.version} · ${S.carte}`}
// nez : onglet présent seulement si la créature a un nez lumineux
function drawNose(){const n=S.nez;$('nav').children[1].hidden=!n;if(n){const l=S.pack.led?'LED':T.nose;$('nav').children[1].lastChild.textContent=l;document.querySelector('#t1 h2').textContent=l}if(!n){if(tab==1)show(0);return}
const nc=[n.color.r,n.color.g,n.color.b],nOn=n.state=='ON',r=document.documentElement.style;r.setProperty('--nose',hex(nc));r.setProperty('--nosef',nOn?hex(nc):'#5a3a2a');
document.querySelectorAll('#logo .ng').forEach(e=>e.style.opacity=nOn?1:0);
$('noseOn').checked=nOn;$('noseBody').classList.toggle('off',!nOn);$('noseSub').textContent=(nOn?T.litN:T.unlitN)+' · '+cap(nm(n.effect));
const nb=$('noseCols');if(K.n!==(K.n=hex(nc))){nb.innerHTML='';let known=false;
NOSE.forEach(c=>{const on=same(c,nc);known=known||on;const s=tile(nb,'glow','',' ',on,()=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}));s.style.background=hex(c);s.style.setProperty('--g',hex(c))});
picker(nb,nc,!known,'glow',c=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}))}
if(!slide.noseLum){$('noseLum').value=n.brightness;fill($('noseLum'))}$('noseLumV').textContent=Math.round($('noseLum').value/2.55)+' %';
const fx=$('fx');if(K.f!==(K.f=n.effect)){fx.innerHTML='';S.effets.forEach(e=>{const b=el('button','chip'+(n.effect==e?' on':''));
b.innerHTML=`<i class="fx fx-${e}"></i>${cap(nm(e))}`;b.onclick=()=>{fx.querySelectorAll('.chip').forEach(x=>x.classList.remove('on'));b.classList.add('on');post('/nez',{effect:e})};fx.appendChild(b)})}}
function drawProg(){const p=S.prog;$('progOn').checked=p.actif;
$('progNow').textContent=!p.actif?T.progOff:!p.plages.length?T.progNone:p.voulu==1?'● '+T.nowOn:p.voulu==0?'○ '+T.nowOff:'';
const d=p.heure?new Date(p.heure*1000):null;
$('clock').textContent=d?T.clock+d.toLocaleString(FR?'fr-FR':'en-GB',{weekday:'long',hour:'2-digit',minute:'2-digit'}):T.unknown;
if(!plDirty&&K.p!==(K.p=JSON.stringify(p.plages)+p.tz)){PL=p.plages.map(o=>({...o}));renderPL();$('tz').value=p.tz;
if(![...$('tz').options].some(o=>o.value==p.tz)){const o=el('option','',p.tz);o.value=p.tz;$('tz').appendChild(o);$('tz').value=p.tz}}}
// séquence d'humeurs (pack) : étapes humeur + durée, comme les plages horaires
let SQ=[],sqDirty=0,sqT=0;
function saveSQ(vite){sqDirty=1;clearTimeout(sqT);sqT=setTimeout(async()=>{const env=JSON.stringify(SQ);await post('/pack',{seq:{e:SQ,m:$('seqM').checked},etat:true});if(JSON.stringify(SQ)==env)sqDirty=0;toast('✓ '+T.saved)},vite?0:900)}
function drawSeq(){const p=S.pack;$('seqB').style.display=p.ok&&p.humeurs[p.humeur]=='sequence'?'':'none';if(!sqDirty&&K.q!==(K.q=JSON.stringify(p.seq))){SQ=p.seq.e.map(o=>[...o]);$('seqM').checked=p.seq.m;renderSQ()}
[...$('seqL').children].forEach((w,i)=>w.classList.toggle('cours',i==p.pas))}
function renderSQ(){const box=$('seqL');box.innerHTML='';SQ.forEach((p,i)=>{const w=el('div','pl'),r=el('div','two'),f=(l,...c)=>{const d=el('div','f');d.style.marginTop=0;d.append(el('label','',l),...c);r.appendChild(d)},opt=(L,v)=>{const s=document.createElement('select');L.forEach(([a,b])=>{const o=el('option','',b);o.value=a;s.appendChild(o)});s.value=v;return s};
const h=opt(S.pack.humeurs.slice(0,-2).map((k,n)=>[n,T.hu[k]]),p[0]);h.setAttribute('aria-label',T.seqH);h.onchange=()=>{p[0]=+h.value;saveSQ()};
const u=opt([[1,'s'],[60,'min']],p[1]%60?1:60),n=document.createElement('input'),d=el('div','two');n.type='number';n.min=1;n.inputMode='numeric';n.setAttribute('aria-label',T.seqD);u.setAttribute('aria-label','min / s');n.value=p[1]/u.value;
n.onchange=u.onchange=()=>{p[1]=Math.min(36000,Math.max(5,Math.round((+n.value||1)*u.value)));if(p[1]%60)u.value=1;n.value=p[1]/u.value;saveSQ()};d.append(n,u);
f(T.seqH,h);f(T.seqD,d);const x=el('button','del');x.innerHTML=svg('trash')+T.del;x.onclick=()=>{SQ.splice(i,1);renderSQ();saveSQ()};w.append(r,x);box.appendChild(w)});$('seqAdd').disabled=SQ.length>=S.pack.seq.max}
$('seqAdd').onclick=()=>{SQ.push([[3,1,2,9,5,8,4,7,6,10][SQ.length%10],120]);renderSQ();saveSQ()};$('seqM').onchange=()=>saveSQ(1);
function renderPL(){const box=$('plages');box.innerHTML='';PL.forEach((p,i)=>{const w=el('div','pl'),dy=el('div','days');
T.days.forEach((l,k)=>{const b=el('button',p.j>>k&1?'on':'',l);b.onclick=()=>{p.j^=1<<k;savePL();b.classList.toggle('on')};dy.appendChild(b)});
w.appendChild(dy);const r=el('div','two');
[['d',T.from],['f',T.to]].forEach(([k,l])=>{const f=el('div','f');f.style.marginTop=0;f.appendChild(el('label','',l));
const t=document.createElement('input');t.type='time';t.value=hm(p[k]);t.onchange=()=>{if(t.value){p[k]=mn(t.value);savePL()}};f.appendChild(t);r.appendChild(f)});
w.appendChild(r);const x=el('button','del');x.innerHTML=svg('trash')+T.del;x.onclick=()=>{PL.splice(i,1);renderPL();savePL()};w.appendChild(x);box.appendChild(w)});
$('plAdd').disabled=PL.length>=(S.prog.max||4)}
function drawNet(){const r=S.reseau;
let s=r.ssid?(r.connecte?`<span class="dot ok" style="display:inline-block;margin-right:6px"></span>${T.netOk} <b>${r.ssid}</b> · ${r.ip}<br><b>http://${S.hote_local}.local</b>`
:`<span class="dot" style="display:inline-block;margin-right:6px"></span>${T.netTry} <b>${r.ssid}</b>…`):`<span class="dot" style="display:inline-block;margin-right:6px"></span>${T.netNo}`;
$('netState').innerHTML=s;$('wifiSub').textContent=r.ssid?(r.connecte?'':T.netTry+' ')+r.ssid:T.netNo;$('haSub').textContent=r.hote?(r.mqtt?T.mqttOk:T.mqttNo):T.mqttNone;
if(K.r!==(K.r=JSON.stringify([r.ssid,r.hote,r.port,r.util]))){$('ssid').value=r.ssid;$('mhost').value=r.hote;$('mport').value=r.port;$('muser').value=r.util;
$('wpass').placeholder=r.mdp_ok?T.kept:'';$('mpass').placeholder=r.mqmdp_ok?T.kept:''}
$('batExt').checked=!!r.bat_ext;$('ecC').checked=!!r.wifi_eco;$('ecH').textContent=tx(T.ecH);$('paTj').checked=!!r.pa_tjrs;$('paH').textContent=tx(r.pa_tjrs?T.paOui:r.ssid?T.paNon:r.bat_ext?T.paExt:T.paSeul).replace('{m}',r.pa_dur);$('paZ').style.display=r.pa_tjrs||(!r.ssid&&r.bat_ext)?'none':'';if(document.activeElement!==$('paD'))$('paD').value=r.pa_dur;drawScr();drawAng();drawPack()}
// modèle d'écran : le verre des modules carrés est monté tête en bas par rapport aux ronds (broches en haut dans les deux cas)
const PCB=['M13 3h22v11a22 22 0 1 1-22 0z','M10 2h28l7 7v42l-6 5H9l-6-5V9z'];
function drawScr(){const v=S.anim.ecran=='carre'?1:0;$('scrSub').textContent=T.scrs[v]+(S.anim.ecran_auto?' · '+T.scrAuto:'');if(K.scr===v)return;K.scr=v;const box=$('scr');box.innerHTML='';
PCB.forEach((p,i)=>{const b=el('button',i==v?'on':'');let s=`<path d="${p}" fill="#2450a8"/>`;
for(let k=0;k<7;k++)s+=`<circle cx="${15+k*3}" cy="7" r="1.1" fill="#ffd9a0"/>`;
if(i)[[7.5,13],[40.5,13],[7.5,50],[40.5,50]].forEach(h=>s+=`<circle cx="${h[0]}" cy="${h[1]}" r="1.9" fill="#0d1020"/>`);
s+='<circle cx="24" cy="33" r="18.5" fill="#05060c"/><circle cx="24" cy="33" r="12" fill="#ff8a4d"/><circle cx="24" cy="33" r="6"/><circle cx="28" cy="28.5" r="2.4" fill="#fff"/>';
b.innerHTML=`<svg viewBox="0 0 48 58">${s}</svg><span>${T.scrs[i]}</span>`;b.onclick=()=>{K.scr=-1;post('/anim',{ecran:i?'carre':'rond'})};box.appendChild(b)})}
// angle des yeux : disques à tourner au doigt, envoyés en continu ; tant que la ligne est ouverte, les yeux montrent la ligne d'horizon
const AN=[0,0];let anLast=0,anOn=0,anT=0,anP=0,anDrag=0;const an180=a=>{a=Math.round(a)%360;return a>180?a-360:a<=-180?a+360:a};
const anTxt=a=>(a>0?'+':'')+a+'°';
function anDraw(){[0,1].forEach(k=>{const d=$('disc'+k);if(!d)return;d.firstChild.setAttribute('transform','rotate('+AN[k]+' 60 60)');d.setAttribute('aria-valuenow',AN[k]);$('anV'+k).textContent=anTxt(AN[k])});
$('angSub').textContent=[1,0].map(k=>T.angEye[k]+' '+anTxt(AN[k])).join(' · ');const m=AN[0]+AN[1];$('angNote').textContent=S.yeux&&S.yeux.state!='ON'?T.angOff:m%90||m/90&1?T.angDiff:T.angSame}
async function anSend(){clearTimeout(anT);anT=0;anP=Date.now();try{await api('/angle',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({g:AN[0],d:AN[1],mire:!!anOn})});S.anim.angle_g=AN[0];S.anim.angle_d=AN[1];return 1}catch(e){if(e!=401)toast(T.off,1)}}
function anSet(k,a){a=an180(a);anLast=k;if(a==AN[k])return;AN[k]=a;anDraw();if(!anT)anT=setTimeout(anSend,Math.max(0,anP+110-Date.now()))}
// aimant : quarts de tour et miroir de l'autre œil, à 2° près
const anSnap=(k,a)=>{for(const c of[0,90,180,-90,-AN[1-k]])if(Math.abs(an180(a-c))<=2)return c;return a};
[1,0].forEach(k=>{                                                       // vu de face : l'œil droit du personnage est à gauche
const w=el('div');w.innerHTML=`<b>${T.angEye[k]}</b><svg class="disc" id="disc${k}" viewBox="0 0 120 120" role="slider" tabindex="0" aria-label="${T.ang} ${T.angEye[k]}" aria-valuemin="-180" aria-valuemax="180"><g><path d="M4 60a56 56 0 0 1 112 0z" fill="#266ebe"/><path d="M4 60a56 56 0 0 0 112 0z" fill="#784822"/><path d="M4 60h112M42 75h36" stroke="#fff" stroke-width="3"/><path d="M60 13l20 20H67v19H53V33H40z" fill="#3ce66e"/><circle cx="60" cy="60" r="57" fill="none" stroke="#fff3" stroke-width="3"/></g></svg>
<div class="pas"><button aria-label="-1°">−</button><output id="anV${k}"></output><button aria-label="+1°">+</button></div>`;$('angs').appendChild(w);
const d=w.querySelector('svg'),b=w.querySelectorAll('button'),at=e=>{const r=d.getBoundingClientRect();return Math.atan2(e.clientY-r.top-r.height/2,e.clientX-r.left-r.width/2)*180/Math.PI};let p,v;
b[0].onclick=()=>anSet(k,AN[k]-1);b[1].onclick=()=>anSet(k,AN[k]+1);
d.onpointerdown=e=>{d.setPointerCapture(e.pointerId);anDrag=1;p=at(e);v=AN[k];e.preventDefault()};
d.onpointermove=e=>{if(!d.hasPointerCapture(e.pointerId))return;const q=at(e);let j=q-p;j-=360*Math.round(j/360);v+=j;p=q;anSet(k,anSnap(k,v))};
d.onpointerup=d.onpointercancel=()=>{anDrag=0};
d.onkeydown=e=>{const s={ArrowLeft:-1,ArrowDown:-1,ArrowRight:1,ArrowUp:1}[e.key];if(s){e.preventDefault();anSet(k,AN[k]+s)}}});
$('angMir').onclick=()=>anSet(1-anLast,-AN[anLast]);$('ang0').onclick=()=>{anSet(0,0);anSet(1,0)};
$('angOk').onclick=async()=>{anOn=0;if(await anSend()){toast(T.saved);$('angB').open=false}else anOn=1};
$('angB').addEventListener('toggle',()=>{const o=$('angB').open;if(o==!!anOn)return;anOn=o;anSend()});setInterval(()=>{if(anOn&&!document.hidden&&!document.body.classList.contains('lock')&&Date.now()-anP>1800)anSend()},900);
function drawAng(){if(!anOn&&!anT&&S.anim.angle_g!=null){AN[0]=S.anim.angle_g;AN[1]=S.anim.angle_d}anDraw()}
$('srOn').onchange=e=>post('/pack',{sourcils:e.target.checked,garder:true,etat:true});$('qrOn').onchange=e=>post('/pack',{qr:e.target.checked,etat:true});$('ledOn').onchange=e=>post('/pack',{led:e.target.checked,garder:true,etat:true});
const versPack=()=>{show(3);$('pkB').open=true;setTimeout(()=>$('pkB').scrollIntoView({behavior:'smooth',block:'center'}),350)};
// option « GlowEyes+ » : clé de l'appareil, puis position et taille du regard, envoyées en continu
const TU=[['x',-45,45,0],['y',-45,45,0],['iris',55,120,100],['pupille',50,160,100],['regard',0,150,100],['lh',0,80,0],['lb',0,80,0],['lp',-40,40,0],['la',0,100,0]],TV={};let tuOn=0,tuT=0,tuP=0;
TU.forEach(([k,a,b],i)=>{const N=T.tuN.concat(T.paN),l=el('div','lbl'),e=document.createElement('input');l.append(el('span','',N[i]),el('b'));l.lastChild.id='tv_'+k;e.type='range';e.id='tu_'+k;e.min=a;e.max=b;e.setAttribute('aria-label',N[i]);
const s=el('div','sl');s.appendChild(e);$(i<5?'tuL':'paL').append(l,s);e.oninput=()=>{TV[k]=+e.value;tuDraw();tuEnv()}});
function tuDraw(){TU.forEach(([k])=>{const e=$('tu_'+k),v=TV[k];e.value=v;fill(e);$('tv_'+k).textContent=k.length>2||k=='la'?v+' %':(v>0&&k!='lh'&&k!='lb'?'+':'')+v})}
function tuEnv(){if(!tuT)tuT=setTimeout(tuSend,Math.max(0,tuP+110-Date.now()))}
async function tuSend(plus){clearTimeout(tuT);tuT=0;tuP=Date.now();const c=rgb($('vaiC').value);
try{const r=await api('/pack',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({...TV,vairon:$('vai').checked,c:{r:c[0],g:c[1],b:c[2]},visee:!!tuOn,...plus})});if(r.status==200)S=await r.json();return r.ok}catch(e){if(e!=401)toast(T.off,1)}}
$('vai').onchange=$('vaiC').onchange=()=>tuSend();
[['tu',0,5],['pa',5,9]].forEach(([n,u,v])=>{const B=$(n+'B');
$(n+'0').onclick=()=>{TU.slice(u,v).forEach(([k,,,o])=>TV[k]=o);if(!u)$('vai').checked=false;tuDraw();tuSend()};
$(n+'Ok').onclick=async()=>{tuOn=0;if(await tuSend({garder:true,etat:true})){toast(T.saved);B.open=false}else tuOn=1};
B.addEventListener('toggle',()=>{const o=$('tuB').open||$('paB').open;if(o==!!tuOn)return;tuOn=o;tuSend()})});setInterval(()=>{if(tuOn&&!document.hidden&&!document.body.classList.contains('lock')&&Date.now()-tuP>1800)tuSend()},900);
let DG=null;const dgVoir=v=>{$('dgP').style.display=$('dgS').style.display=$('dgC').style.display=v?'':'none';$('dgGo').style.display=v?'none':''};
$('dgGo').onclick=async()=>{$('dgGo').disabled=true;try{S=await(await api('/etat',{cache:'no-store'})).json();let j='';try{const r=await api('/journal',{cache:'no-store'});if(r.ok)j=await r.text()}catch(e){}
const R=S.reseau,prive=[R.ssid,R.hote,R.util,S.nom,S.hote_local,S.wifi].filter(x=>x&&String(x).length>2).sort((a,b)=>b.length-a.length),net=l=>prive.reduce((a,x)=>a.split(x).join('[...]'),l).replace(/\d{1,3}(\.\d{1,3}){3}/g,'[adresse]').replace(/[0-9a-f]{2}(:[0-9a-f]{2}){5}/gi,'[borne]');
DG={version:S.version,carte:S.carte,edition:['gratuite','plus','pro','essai'][S.pack.edition]||String(S.pack.edition),creature:S.creature,oeil:S.pack.oeil,humeur:S.pack.humeur,nez:S.nez?S.nez.state=='ON'?S.nez.effect:'non':'sans',yeux:S.yeux.state=='ON',duree_s:S.duree_s,reveil:S.reveil,memoire:S.memoire,memoire_min:S.memoire_min,bloc:S.bloc,images:Math.round(S.ips),wifi_maison:R.connecte,rssi:R.connecte?S.rssi:undefined,wifi_eco:R.wifi_eco,ha:R.mqtt,ap:S.pa,batterie_mv:S.batterie,langue:FR?'fr':'en',demarrages:S.demarrages,panne:S.panne,journal:j.split('\n').filter(x=>x.trim()).slice(-30).map(x=>net(x).slice(0,140))};
const {journal,...m}=DG;$('dgP').textContent=(S.pack.num||'')+'\n'+Object.entries(m).filter(x=>x[1]!==undefined).map(x=>x[0]+' : '+(typeof x[1]=='object'?JSON.stringify(x[1]):x[1])).join('\n')+'\n\n'+journal.join('\n');$('dgM').textContent=T.dgH;dgVoir(1)}catch(e){if(e!==401)toast(T.off,1)}$('dgGo').disabled=false};
$('dgS').onclick=async()=>{const b=$('dgS');b.disabled=true;let m=T.dgOff;try{const c=new AbortController(),t=setTimeout(()=>c.abort(),12000);const r=await fetch(BOUT+'/wp-json/mpi-gloweyes/v1/diagnostic',{method:'POST',signal:c.signal,body:new URLSearchParams({n:S.pack.num||'',d:JSON.stringify(DG)})});clearTimeout(t);const j=await r.json();if(j.etat=='ok'){m=T.dgOk+j.code;dgVoir(0)}else m=r.status==429?T.dgW:T.dgF}catch(e){}$('dgM').textContent=m;b.disabled=false};
$('dgC').onclick=async()=>{let ok=false;try{if(navigator.clipboard){await navigator.clipboard.writeText($('dgP').textContent);ok=true}}catch(e){}if(!ok){const g=getSelection(),r=document.createRange();r.selectNodeContents($('dgP'));g.removeAllRanges();g.addRange(r);ok=document.execCommand('copy');g.removeAllRanges()}if(ok)toast(T.dgCo)};
$('pkCopy').onclick=async()=>{const i=$('pkNum');i.focus();i.setSelectionRange(0,99);let ok=false;try{if(navigator.clipboard){await navigator.clipboard.writeText(i.value);ok=true}else ok=document.execCommand('copy')}catch(e){ok=document.execCommand('copy')}if(ok)toast(T.pkCopied)};
// achat : la page du site reçoit le numéro et l'adresse de cet appareil ; au retour la clé revient dans l'adresse (#cle=), sinon l'appli la redemande
const BOUT='https://3dprintmyidea.fr',mem=(k,v)=>{try{if(v===undefined)return localStorage.getItem(k);v===null?localStorage.removeItem(k):localStorage.setItem(k,v)}catch(e){return null}};
let cleQR=null,liT=0,liV=0;const aCle=()=>S.pack.voulue>0&&!S.pack.essai.cours,etats=j=>[j.etat,(j.pro||{}).etat].filter(Boolean);
const boutique=x=>{if(navigator.onLine===false){toast(T.pkWeb,1);return}mem('achat',Date.now());window.open(BOUT+'/gloweyes/'+(x=='pro'?'pro/?':'licence/?'+x)+'n='+S.pack.num+'&l='+(FR?'fr':'en')+'&r='+encodeURIComponent(location.origin)+'&t='+Date.now(),'_blank')};
$('pkBuy').onclick=$('esK').onclick=()=>boutique('');$('trGo').onclick=()=>boutique('transfert=1&');$('prGo').onclick=()=>boutique('pro');$('esL').onclick=()=>{mem('esVu',S.pack.essai.cours?1:2);drawPack()};
$('dlGo').onclick=()=>post('/pack',{telecharger:true});
$('esGo').onclick=async()=>{if(!S.reseau.connecte)return toast(T.dlNet(T.dlN[1]),1);try{const r=await api('/pack',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({essai:true})});if(!r.ok)return toast(T.esF,1);S=await r.json();draw();if(S.pack.attente)return;toast(T.esGo);show(0);scrollTo(0,0)}catch(e){if(e!=401)toast(T.off,1)}};
async function poserCle(c){const r=await api('/pack',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({cle:c})});if(!r.ok)return false;S=await r.json();mem('achat',null);draw();toast(S.pack.attente?T.dlOn(T.dlN[S.pack.voulue]):T.pkYes);return true}
async function licence(){if(!S||document.body.classList.contains('lock'))return;
if(cleQR){const c=cleQR;cleQR=null;if(!aCle()||S.pack.voulue<2){versPack();try{if(!await poserCle(c))toast(T.pkBad,1)}catch(e){if(e==401)cleQR=c}}return}
if((aCle()||S.pack.retiree)&&!liV){liV=1;try{const j=await(await fetch(BOUT+'/wp-json/mpi-gloweyes/v1/licence?n='+S.pack.num,{cache:'no-store'})).json();if(S.pack.retiree?etats(j).includes('prete'):etats(j).some(e=>/^(retiree|transferee)$/.test(e))){await api('/pack',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({verifier:true})});setTimeout(load,6000)}}catch(e){}return}
const a=+mem('achat')||0;if(S.pack.voulue>1||!a||Date.now()-a>6048e5||Date.now()-liT<(Date.now()-a<18e5?6e3:6e4))return;liT=Date.now();
try{const j=await(await fetch(BOUT+'/wp-json/mpi-gloweyes/v1/licence?n='+S.pack.num,{cache:'no-store'})).json(),c=(j.pro||{}).cle||(aCle()?'':j.cle);if(c)await poserCle(c)}catch(e){}}
document.addEventListener('visibilitychange',()=>{if(!document.hidden){liT=liV=0;licence()}});$('pkB').addEventListener('toggle',()=>{if($('pkB').open&&S&&!aCle()&&mem('achat')){liT=0;licence()}});
// suivi : rien ne part sans un oui ; une fois par jour, depuis le téléphone (l'appareil lui-même n'envoie rien)
function suivi(){const s=S.pack.suivi,av=mem('suivi');if(!s&&av!==null){mem('suivi',null);post('/suivi',{ok:av==='1'});return}
$('suQ').style.display=S.depot&&!s?'':'none';$('suB').style.display=S.depot?'':'none';$('suC').checked=s===1;
if(!S.depot||s!==1||S.reseau.connecte)return;const j=new Date().toISOString().slice(0,10),k=S.pack.num+j;if(mem('suiviJ')===k)return;mem('suiviJ',k);
fetch(BOUT+'/wp-json/mpi-gloweyes/v1/appareil',{method:'POST',body:new URLSearchParams({n:S.pack.num,v:S.version,carte:S.carte,creature:S.creature,e:S.pack.edition,d:aCle()?3:S.pack.essai.cours?1:S.pack.essai.vu?2:0,l:FR?'fr':'en'})}).catch(()=>mem('suiviJ',null))}
const suChoix=async v=>{const av=S.pack.suivi;await post('/suivi',{ok:v==='1'});suivi();if(v==='0'&&av===1){mem('suiviJ',null);fetch(BOUT+'/wp-json/mpi-gloweyes/v1/appareil',{method:'POST',body:new URLSearchParams({n:S.pack.num,oublier:1})}).catch(()=>{})}};
$('suO').onclick=()=>suChoix('1');$('suN').onclick=()=>suChoix('0');$('suC').onchange=e=>suChoix(e.target.checked?'1':'0');
$('pkGo').onclick=async()=>{const c=$('pkIn').value.trim();if(!c)return;$('pkGo').disabled=true;try{const r=await api('/pack',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({cle:c})});
if(r.ok){S=await r.json();draw();$('pkIn').value='';if(!S.pack.attente)toast(T.pkYes)}else toast(T.pkBad,1)}catch(e){if(e!=401)toast(T.off,1)}$('pkGo').disabled=false};
function drawPack(){const p=S.pack;const e=p.essai,min=Math.max(1,Math.ceil((e.max-e.vu)/60)),ret=p.retiree||0,fin=!p.ok&&!ret&&e.vu>=e.max;$('pkSub').textContent=e.cours?T.esC(min):p.ok?T.pkOn:ret?T.reN[ret]:fin?T.esF:T.pkOff;$('pkTxt').textContent=e.cours?T.esT:p.ok?T.pkTxtOn:ret?T.reT:fin?T.esFT:T.pkTxt;$('esB').style.display=p.ok||e.vu>=e.max||ret?'none':'';$('pkBuy').classList.toggle('main',p.ok||e.vu>0);
$('esQ').style.display=(e.cours&&!mem('esVu'))||(fin&&mem('esVu')!=='2')?'':'none';$('esH').textContent=e.cours?T.esC(min):T.esF;$('esP').textContent=e.cours?T.esT:T.esFT;$('pkNum').value=p.num;const V=T.dlN[p.attente?Math.max(1,p.voulue):p.edition==2&&S.pro&&S.pro.ok?2:1];document.querySelector('#pkB h2').textContent=V;
$('dlB').style.display=p.attente?'':'none';$('dlT').textContent=p.essais?T.dlRe(V,p.essais,p.coupure,p.erreur,S.reseau.connecte?p.dans:-1):p.erreur?T.dlKo(V,p.erreur):S.reseau.connecte?T.dlOn(V):T.dlNet(V);$('dlT').style.color=p.erreur||p.essais?'var(--bad)':'';$('dlGo').parentNode.style.display=(p.erreur||p.essais)&&S.reseau.connecte?'':'none';if(p.attente)$('pkSub').textContent='…';
$('c3N').style.display=S.carte=='xiao_c3'&&p.voulue<1?'':'none';const libre=p.voulue<1||e.cours;$('pkCle').style.display=p.attente||p.voulue>1?'none':'';document.querySelectorAll('.pkA').forEach(x=>{if(!libre)x.style.display='none';else if(x.id!='esB')x.style.display=''});$('pkManT').textContent=libre?T.pkMan:T.pkMan2;$('srR').style.display=p.ok&&S.anim.style?'':'none';$('srOn').checked=p.sourcils;$('ledR').style.display=p.ok&&(p.led||!S.nez)?'':'none';$('ledOn').checked=p.led;$('qrR').style.display=p.ok?'':'none';$('qrOn').checked=p.qr;$('ledSub').textContent=T.ledS+p.broche;$('tuB').style.display=$('paB').style.display=$('angB').style.display=p.ok?'':'none';
if(!tuOn&&!tuT){TU.forEach(([k])=>TV[k]=p[k]);$('vai').checked=p.vairon;$('vaiC').value=hex([p.c.r,p.c.g,p.c.b]);tuDraw()}}
function drawUpd(){const m=S.maj,b=$('updBtn');$('autoBox').style.display=S.depot?'':'none';$('autoU').checked=!!m.auto;$('updBox').style.display=S.depot?'':'none';
const vs=$('verState');vs.className=m.dispo?'new':(m.derniere?'ok':'');vs.textContent=S.version+(m.dispo?` · ${T.avail} : ${m.derniere}`:m.derniere?' · ✓ '+T.uptodate:'');
let s='';if(m.dispo&&m.notes)s+=`<div class="chg">${m.notes.replace(/</g,'&lt;')}</div>`;if(S.depot&&m.erreur)s+=`<div class="note" style="color:var(--bad)">${m.erreur}</div>`;
if(S.depot&&!S.reseau.connecte)s+=`<div class="note">${T.needNet}</div>`;if(m.en_cours)s+=`<div class="note">${m.derniere?T.majTo(m.derniere):T.updating}</div>`;const mv=mem('majDe');if(mv&&mv!=S.version){mem('majDe',null);toast(T.majOk(mv,S.version))}if(m.origine&&!m.dispo)s+=`<div class="note"${m.origine==1?' style="color:var(--ok)"':''}>${m.origine==1?T.signed:T.unsigned}</div>`;$('updState').innerHTML=s;demarrages();
b.innerHTML=m.dispo?svg('dl')+T.install+m.derniere:svg('search')+T.check;b.classList.toggle('main',!!m.dispo);b.disabled=!S.reseau.connecte||m.en_cours;nfMaj()}
function range(id,path){const e=$(id);
e.oninput=()=>{slide[id]=1;fill(e);$(id+'V').textContent=Math.round(e.value/2.55)+' %';clearTimeout(tmr[id]);tmr[id]=setTimeout(()=>post(path,{brightness:+e.value}),120)};
e.onchange=()=>{clearTimeout(tmr[id]);post(path,{brightness:+e.value}).then(()=>slide[id]=0)}}
range('eyesLum','/yeux');range('noseLum','/nez');
TZ.forEach(([l,v])=>{const o=el('option','',l);o.value=v;$('tz').appendChild(o)});
$('eyesOn').onchange=e=>post('/yeux',{state:e.target.checked?'ON':'OFF'});
$('noseOn').onchange=e=>post('/nez',{state:e.target.checked?'ON':'OFF'});
$('blink').onclick=()=>{post('/cligner');const g=$('logo');g.classList.remove('blink');void g.offsetWidth;g.classList.add('blink')};$('wink').onclick=()=>post('/clin');
$('progOn').onchange=e=>post('/prog',{actif:e.target.checked});
document.querySelectorAll('#lang button').forEach(b=>{b.classList.toggle('on',(b.dataset.l=='fr')==FR);b.onclick=()=>{localStorage.setItem('lang',b.dataset.l);location.reload()}});
$('plAdd').onclick=()=>{if(PL.length<(S.prog.max||4)){PL.push({j:127,d:16*60,f:23*60});renderPL();if(PL.length==1)$('progOn').checked=true,post('/prog',{actif:true});savePL()}};
// plages : enregistrées toutes seules, une seconde après la dernière retouche
function savePL(){plDirty=true;clearTimeout(tmr.pl);tmr.pl=setTimeout(async()=>{const env=JSON.stringify(PL);await post('/prog',{plages:PL});if(JSON.stringify(PL)==env)plDirty=false;toast('✓ '+T.saved)},1000)}
$('tz').onchange=async()=>{await post('/prog',{tz:$('tz').value});toast('✓ '+T.saved)};
$('scan').onclick=async()=>{$('scan').disabled=true;try{const l=await(await api('/scan')).json();const d=$('ssids');d.innerHTML='';
l.forEach(s=>{const o=document.createElement('option');o.value=s;d.appendChild(o)});$('ssid').focus()}catch(e){}$('scan').disabled=false};
async function saveNet(o){busy++;try{await api('/reseau',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});toast(tx(T.restart));
document.body.classList.add('wait');setTimeout(()=>{busy=0;location.reload()},9000)}catch(e){busy--;if(e!=401)toast(T.off,1)}}
$('netSave').onclick=()=>saveNet({ssid:$('ssid').value.trim(),mdp:$('wpass').value});
$('mqSave').onclick=()=>saveNet({hote:$('mhost').value.trim(),port:+$('mport').value||1883,util:$('muser').value.trim(),mqmdp:$('mpass').value});
$('whoSave').onclick=()=>{const n=$('nomIn').value.trim();if(n)saveNet({nom:n,creature:S.creatures.indexOf(pick)})};
$('netForget').onclick=()=>saveNet({ssid:''});
$('paD').onchange=async e=>{const n=Math.min(240,Math.max(1,Math.round(+e.target.value)||20));e.target.value=n;await post('/reseau',{pa_dur:n});toast(T.saved)};
$('ecC').onchange=async e=>{await post('/reseau',{wifi_eco:e.target.checked});toast(T.saved)};
$('paTj').onchange=async e=>{await post('/reseau',{pa_tjrs:e.target.checked});toast(T.saved)};
$('batExt').onchange=e=>{if(confirm(tx(T.batAsk)))saveNet({bat_ext:e.target.checked});else e.target.checked=!e.target.checked};
$('autoU').onchange=async e=>{const v=e.target.checked;await post('/maj/auto',{on:v});toast(S.maj.auto?T.autoOn:T.autoOff)};
$('updBtn').onclick=async()=>{if(!S.maj.dispo){await post('/maj/verifier');toast(S.maj.dispo?T.avail+' : '+S.maj.derniere:(S.maj.erreur?T.fail+S.maj.erreur:'✓ '+T.uptodate),!!S.maj.erreur);return}
mem('majDe',S.version);await post('/maj/installer');$('bar').style.display='block';$('bar').classList.add('ind');toast(S.maj.derniere?T.majTo(S.maj.derniere):tx(T.updating));busy++;setTimeout(()=>location.reload(),60000)};
// remise à neuf : la page garde la marche à suivre, le téléphone perd la créature en route
let nfV='';function nfMaj(){const m=S.maj;if(nfV&&m.erreur&&!m.en_cours)nfV=T.fail+m.erreur;if(nfV)$('nfT').textContent=nfV;else{const h=S.reseau.connecte?T.rpH+T.nfH:T.nfHs;if(nfMaj.h!=h)$('nfT').innerHTML=nfMaj.h=h}$('nfGo').disabled=!!m.en_cours;$('rpGo').disabled=!!m.en_cours||!S.reseau.connecte}
async function refaire(net,o){try{const r=await api(net?'/maj/neuf':'/usine',{method:'POST',headers:{'Content-Type':'text/plain'},body:o});
if(!r.ok)return toast(T.fail+await r.text(),1);S.maj.erreur='';nfV=o=='REPARER'?T.rpOn:net?T.nfOn:T.nfOs;nfMaj();$('nfGo').disabled=$('rpGo').disabled=true;if(o=='REPARER')setTimeout(()=>location.reload(),90000)}catch(e){if(e!=401)toast(T.off,1)}}
$('nfGo').onclick=()=>{if(confirm(T.nfA))refaire(S.reseau.connecte,'EFFACER')};$('rpGo').onclick=()=>refaire(true,'REPARER');
// fichier choisi : contrôlé tout de suite (empreinte calculée ici, signature vérifiée par la carte), envoyé seulement après un appui sur « Installer »
const refus=r=>({SIGNATURE:T.sigNo.replace('{F}','gloweyes-'+S.carte+'.bin'),CARTE:T.sigCard}[r]||r);
let fic;$('maj').onchange=async e=>{const f=e.target.files[0];if(!f)return;const dit=(t,c)=>{$('ficT').textContent=t;$('ficT').style.color=c||''};
fic=0;$('fic').style.display='block';$('ficB').style.display='none';dit(T.ficLu);await new Promise(r=>setTimeout(r,60));
let v='',r='SIGNATURE';try{if(f.size<4e6){const o=new Uint8Array(await new Response(f).arrayBuffer()),n=o.length-128,s=(a,l)=>String.fromCharCode(...o.subarray(n+a,n+a+l)).replace(/\0+$/,'');
if(n>0&&s(0,8)=='GLOWSIG1'){v=s(24,24);r=await(await api('/maj/controle',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({carte:s(8,16),version:v,
sha:sha(o.subarray(0,n)).map(x=>x.toString(16).padStart(2,'0')).join(''),sig:btoa(String.fromCharCode(...o.subarray(n+49,n+49+o[n+48])))})})).text()}}}catch(x){r=x==401?'':T.off}
e.target.value='';if(!r){$('fic').style.display='none';return}
if(r!='OK'){dit(f.name+' : '+refus(r),'var(--bad)');return}
fic=f;dit('GlowEyes '+v+(v==S.version?' ('+T.ficDeja+')':'')+' · '+T.signed,'var(--ok)');$('ficB').innerHTML=svg('dl')+T.install;$('ficB').append(v);$('ficB').style.display=''};
$('ficB').onclick=()=>{const f=fic;if(!f)return;fic=0;$('fic').style.display='none';const fd=new FormData();fd.append('f',f,f.name);
const x=new XMLHttpRequest(),bar=$('bar');bar.style.display='block';bar.classList.remove('ind');toast(tx(T.updating));busy++;
x.upload.onprogress=p=>bar.firstChild.style.width=(100*p.loaded/p.total)+'%';
x.onload=()=>{if(x.status==401){busy--;bar.style.display='none';verrou()}else if(x.responseText=='OK'){toast(T.done);setTimeout(()=>location.reload(),9000)}else{busy--;bar.style.display='none';toast(T.fail+refus(x.responseText),1)}};
x.onerror=()=>{busy--;toast(T.fail+T.off,1)};x.open('POST','/maj');x.send(fd)};
// réglages : une seule ligne ouverte à la fois
document.querySelectorAll('.set>details').forEach(d=>d.ontoggle=()=>{if(d.open)document.querySelectorAll('.set>details[open]').forEach(o=>{if(o!=d)o.open=false})});
// QR code de l'œil : http://nom.local/#k=<code provisoire> ; vaut aussi si la page était déjà ouverte
function lireQR(){const l=/^#cle=([\w%+/=-]{80,200})$/.exec(location.hash);if(l){history.replaceState(null,'','/');cleQR=decodeURIComponent(l[1]);licence();return}const q=/^#k=(\w+)$/.exec(location.hash);if(!q)return;history.replaceState(null,'','/');if(document.body.classList.contains('lock'))essayer(q[1],T.lkOld)}
load().then(lireQR);addEventListener('hashchange',lireQR);setInterval(load,5000);
</script></body></html>)=====";
