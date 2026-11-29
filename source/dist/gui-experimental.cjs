"use strict";Object.defineProperties(exports,{__esModule:{value:!0},[Symbol.toStringTag]:{value:"Module"}});const l=require("solid-js"),m=require("effect"),o=require("@opencode/plugin/gui"),s=require("node:fs/promises"),b=require("node:fs"),f=require("node:path"),i=o.Ipc.define({id:"opencode-wallpaper.file",methods:{read:{input:m.Schema.String,output:m.Schema.String},current:{output:m.Schema.String},save:{input:m.Schema.String}}}),v={".png":"image/png",".jpg":"image/jpeg",".jpeg":"image/jpeg",".webp":"image/webp",".gif":"image/gif",".bmp":"image/bmp",".avif":"image/avif"},h=async e=>{const t=await s.readFile(e);return`data:${v[w(e)]??"application/octet-stream"};base64,${t.toString("base64")}`};function w(e){const t=e.lastIndexOf(".");return t<0?"":e.slice(t).toLowerCase()}function S(){if(typeof __dirname=="string"){const e=f.join(__dirname,"..","wallpaper.txt");if(b.existsSync(e))return e}return"D:/Programar/opencode-wallpaper/wallpaper.txt"}const y=e=>{const t=S();e.provide(i,{read:r=>h(r),current:async()=>{try{const r=(await s.readFile(t,"utf8")).replace(/^\uFEFF/,"").trim();if(!r)return"";const c=await s.stat(r);return`${r}|${c.mtimeMs}`}catch{return""}},save:async r=>{await s.writeFile(t,r,"utf8")}})},k=o.Plugin.define({stores:{image:o.Store.global(m.Schema.String,"")},i18n:{en:{"command.choose":"Choose background image","command.clear":"Remove background image","command.group":"Appearance"},pt:{"command.choose":"Escolher imagem de fundo","command.clear":"Remover imagem de fundo","command.group":"Aparência"},"pt-BR":{"command.choose":"Escolher imagem de fundo","command.clear":"Remover imagem de fundo","command.group":"Aparência"}}}),_=o.Plugin.define({...k,main:y,setup(e){const[t,r]=l.createSignal(""),c=async a=>{if(!a){e.stores.image.set(""),r(""),await e.main(i).save("").catch(()=>{});return}try{const n=await e.main(i).read(a);e.stores.image.set(a),r(n),await e.main(i).save(a).catch(()=>{})}catch(n){console.error("opencode-wallpaper: could not read image",n)}},d=e.stores.image.value;d&&c(d);let g="";const p=setInterval(()=>{e.main(i).current().then(async a=>{if(a===g)return;if(g=a,!a){r("");return}const n=a.slice(0,a.lastIndexOf("|"));if(n)try{r(await e.main(i).read(n))}catch(u){console.error("opencode-wallpaper: could not read image",u)}}).catch(()=>{})},1500);return e.add(o.Style,()=>{const a=t();if(a)return`
:root, html, body, #root {
  background-color: transparent !important;
  background-image: url("${a}") !important;
  background-size: cover !important;
  background-position: center !important;
  background-repeat: no-repeat !important;
  background-attachment: fixed !important;
}
:root {
  --v2-background-bg-base: rgba(12, 12, 14, 0.45) !important;
  --v2-background-bg-deep: rgba(12, 12, 14, 0.55) !important;
  --v2-background-bg-layer-01: rgba(18, 18, 20, 0.58) !important;
  --v2-background-bg-layer-02: rgba(24, 24, 26, 0.62) !important;
  --v2-background-bg-layer-03: rgba(30, 30, 32, 0.68) !important;
  --v2-background-bg-layer-04: rgba(36, 36, 38, 0.72) !important;
}
`}),e.add(o.Command,()=>({id:"choose",title:e.t("command.choose"),group:e.t("command.group"),run:async()=>{const[a]=await e.desktop?.pick({title:e.t("command.choose"),extensions:["png","jpg","jpeg","webp","gif","bmp","avif"]})??[];a&&await c(a)}})),e.add(o.Command,()=>({id:"clear",title:e.t("command.clear"),group:e.t("command.group"),run:()=>{c("")}})),()=>clearInterval(p)}});exports.default=_;
