import re
h=open('../panel/index.html').read()
def R(a,b,n=1):
    global h
    assert h.count(a)==n,(a[:70],h.count(a)); h=h.replace(a,b)
# menü bağlantıları (yalnız geniş ekranda görünür)
R('<nav id="nav" aria-label="Bölümler">','''<nav id="nav" aria-label="Bölümler"><a href="#ana" class="ws"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M4 11l8-7 8 7v9H4zM10 20v-5h4v5"/></svg>Ana sayfa</a>''')
R('<span id="nvI" aria-hidden="true">','<a href="#profil" class="ws"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="8.500" r="4"/><path d="M4.500 20c0-4 3.400-6 7.500-6s7.500 2 7.500 6"/></svg>Profil</a><span id="nvI" aria-hidden="true">')
P={'v':'M12 5v14M5 12h14','m':'M4 17h16M6 17v-2a6 6 0 0 1 12 0v2M10 9.500V7h4v2.500','i':'M4 8h16v11H4zM9 8V5h6v3M4 13h16','h':'M13 3L5 14h6l-1 7 8-11h-6z'}
T=[('v','Yeni video','Fikrini yaz, sıraya ekle'),('m','Meslek fikirleri','Az bilinen işler'),('i','İş fikirleri','Yeni kanal ve dizi fikri'),('h','Hızlı merak','Kısa bir soru, net cevap')]
kut=''.join(f'<button type="button" class="wsK" data-w="{k}"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="{P[k]}"/></svg><b>{a}</b><small>{b}</small></button>' for k,a,b in T)
css='''<style>
#nav .ws{display:none}
.wsB{text-align:center;margin:clamp(34px,9vh,84px) 0 22px}.wsB h1{font-size:clamp(30px,4.4vw,46px);line-height:1.1;letter-spacing:-.02em;text-wrap:balance}
#v-ana{padding-top:0!important}
#v-ana #lkf{max-width:560px!important}
#v-ana .lk,#v-ana .lk:has(#lnk:focus),#v-ana .lk.dolu{width:100%!important;max-width:560px!important}
#v-ana .lk #lnk{height:58px;min-height:58px;border-radius:29px;line-height:36px;padding-left:58px;padding-right:62px;text-align:left}
#v-ana .lk>button{right:9px;top:9px;width:40px!important;min-width:40px!important;height:40px;min-height:40px;background:var(--or)}
#v-ana #live{left:6px;top:6px}
#v-ana #gm{top:12px}
.wsG{display:grid;grid-template-columns:1fr 1fr;gap:12px;margin:34px 0 0}
.wsK{display:grid;justify-items:start;align-content:start;gap:2px;text-align:left;padding:16px;border-radius:18px;background:var(--soft);border-color:transparent;line-height:1.3}
.wsK svg{width:26px;height:26px;margin-bottom:12px;fill:none;stroke:var(--ort);stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.wsK b{font-size:17px}.wsK small{font-size:14px;font-weight:400;color:var(--mut)}
.wsK:hover,.wsV:hover .wsR{border-color:var(--or)}
.wsS{margin-top:38px}.wsS[hidden]{display:none}.wsS>div:first-child{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px}.wsS h2{font-size:21px;margin:0}
.wsS>div:first-child button{border:0;color:var(--ort);padding:0 4px}
#wsL{display:flex;gap:12px;overflow-x:auto;scroll-snap-type:x proximity;margin:0 calc(-1*max(16px,3vw));padding:0 max(16px,3vw) 8px;scrollbar-width:none}
.wsV{flex:0 0 132px;scroll-snap-align:start;scroll-margin-left:16px;border:0;padding:0;border-radius:0;display:grid;gap:8px;align-content:start;text-align:left;line-height:1.3;font-size:15px}
.wsR{display:block;aspect-ratio:9/16;border-radius:14px;overflow:hidden;border:1.5px solid var(--line);background:var(--soft);transition:border-color .15s}.wsR img{width:100%;height:100%;object-fit:cover;display:block}
.wsV b{font-weight:600;display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;overflow:hidden}
@media(min-width:900px){
#app{max-width:none;padding:0 40px 60px calc(252px + 40px)}
#app>.top,#app>main{max-width:1080px;margin-inline:auto}
#nav{inset:0 auto 0 0;width:252px;height:100dvh;display:flex;flex-direction:column;align-items:stretch;justify-content:flex-start;gap:4px;padding:18px 14px;border:0;border-right:1.5px solid var(--line);background:var(--soft)}
#nav a,#nav .ws{display:flex;flex-direction:row;align-items:center;justify-content:flex-start;gap:14px;flex:none!important;height:48px!important;min-height:48px!important;padding:0 14px;border-radius:14px;font-size:16px;font-weight:600;color:var(--mut);position:relative}
#nav a svg{width:23px;height:23px;margin:0}
#nav a:hover{color:var(--ink)}
#nav a[aria-current]{background:color-mix(in srgb,var(--or) 16%,var(--bg));color:var(--ink)}
#nav a .urI{left:auto!important;right:16px;top:18px!important}
#nvK{order:-1;align-self:flex-start;width:52px;height:52px;min-height:52px;margin:0 0 20px 8px;box-shadow:none;overflow:visible;background:none;position:relative}
#nvK svg{border-radius:50%}
#nvK::after{content:"Topkafa";position:absolute;left:66px;top:50%;transform:translateY(-50%);font-size:21px;font-weight:800;color:var(--ink)}
#nvI{display:none}
.wsG{grid-template-columns:repeat(4,1fr);gap:14px}.wsK{padding:20px}
#wsL{margin:0;padding:0;display:grid;grid-template-columns:repeat(6,1fr);gap:16px;overflow:visible}.wsV{flex:none}
#wsL .wsV:nth-child(n+7){display:none}
.hb{left:calc(50% + 126px)!important;bottom:28px!important}
#v-ornekler,#v-sonuclar,#v-kurallar,#v-profil{max-width:680px;margin-inline:auto}
}
@media(prefers-reduced-motion:reduce){.wsR{transition:none}}
</style>'''
R('<section class="view" id="v-ana" hidden aria-label="Ana ekran">',css+'<section class="view" id="v-ana" hidden aria-label="Ana ekran"><div class="wsB"><h1>Bugün ne üretiyoruz?</h1></div>')
i=h.index("c()})()</script></section>"); e=i+len("c()})()</script>")
h=h[:e]+f'<div class="wsG">{kut}</div><section class="wsS" id="wsS" hidden aria-labelledby="wsH"><div><h2 id="wsH">Son videolar</h2><button type="button" id="wsT">Tümü</button></div><div id="wsL"></div></section>'+h[e:]
R("const drawProf=()=>{","const drawProf=()=>{wsCiz();")
R("addEventListener('hashchange',route);","""addEventListener('hashchange',route);
/* ANA SAYFA: kısayollar ve son videolar */
let wsA='';function wsCiz(){const L=VID.filter(v=>Number(v.stage)>=8&&!v.silindi).sort((a,b)=>(Number(b.doneAt||b.at)||0)-(Number(a.doneAt||a.at)||0)).slice(0,8),a=JSON.stringify(L.map(v=>[v.kid,vKap(v),v.title]));if(a===wsA)return;wsA=a;$('wsS').hidden=!L.length;$('wsL').replaceChildren(...L.map(v=>{const r=el('span',{className:'wsR'},kapR(v)),b=btn('',()=>{location.hash='#uretim';tab('done');setTimeout(()=>{const c=[...document.querySelectorAll('#vi article.done')].find(x=>x.querySelector('.hd')?.textContent.includes(S(v.title)));if(!c)return;const h=c.querySelector('.hd');if(h.getAttribute('aria-expanded')!=='true')h.click();c.scrollIntoView({block:'start'})},450)},'wsV');b.append(r,el('b',{textContent:S(v.title)}));return b}))}
$('wsT').onclick=()=>{location.hash='#uretim';tab('done')};
document.querySelectorAll('.wsK').forEach(b=>b.onclick=()=>{const w=b.dataset.w;if(w==='v'){location.hash='#uretim';tab('wip');$('ask').hidden=false;$('ykB').setAttribute('aria-expanded',true);return}const n={i:4,m:6,h:7}[w];location.hash='#ornekler';setTimeout(()=>{if(!(ozA&&OW===n))ozPn[n].click();ozPn[n].scrollIntoView({block:'start',behavior:azH()?'auto':'smooth'})},450)});""")
open('index.html','w').write(h)
s=''.join(re.findall(r'<script(?![^>]*src)[^>]*>(.*?)</script>',h,re.S)[-1:]);open('/tmp/a.js','w').write(s)
