import fs from 'node:fs';
import {createHash} from 'node:crypto';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const read=p=>fs.readFileSync(path.join(root,p),'utf8');
const write=(p,s)=>{const dest=path.join(root,p);fs.mkdirSync(path.dirname(dest),{recursive:true});fs.writeFileSync(dest,s)};
const version=JSON.parse(read('version.json'));
const verification=fs.existsSync(path.join(root,'data/code-tests.json'))?JSON.parse(read('data/code-tests.json')):{};
const languages={py:['Python','py','python'],js:['JavaScript','js','node'],ts:['TypeScript','ts','npx tsx'],rs:['Rust','rs','rustc'],cpp:['C++','cpp','g++'],java:['Java','java','javac']};
const details=fs.existsSync(path.join(root,'data/details.json'))?JSON.parse(read('data/details.json')):{};
const coreCredit='Christmas Code Express Core';
const initialCredits=JSON.parse(read('data/initial-credit-files.json'));
const solutionCredits=JSON.parse(read('data/credits.json'));
const creditKey=/^[0-9]{4}-(?:[1-9]|1[0-9]|2[0-5])-[12]\.(?:py|js|cpp|ts|rs|java)$/;
const handle=/^[a-z0-9](?:[a-z0-9]|-(?=[a-z0-9])){0,38}$/i;
if(!Array.isArray(initialCredits)||!initialCredits.length||initialCredits.some(k=>typeof k!=='string'||!creditKey.test(k))
  ||new Set(initialCredits).size!==initialCredits.length)throw Error('Invalid initial-credit-files.json baseline');
if(!solutionCredits||typeof solutionCredits!=='object'||Array.isArray(solutionCredits))
  throw Error('data/credits.json must map solution keys to arrays of public GitHub handles');
const coreFiles=new Set(initialCredits), usedCredits=new Set(), allFiles=new Set();
for(const [k,authors] of Object.entries(solutionCredits)){
 if(!creditKey.test(k)||!Array.isArray(authors)||!authors.length||authors.some(a=>typeof a!=='string'||!handle.test(a))
  ||new Set(authors.map(a=>a.toLowerCase())).size!==authors.length)
  throw Error('Invalid credit entry in data/credits.json: '+k);
}
const origins=fs.existsSync(path.join(root,'data/provenance.json'))?JSON.parse(read('data/provenance.json')):{};
function importedSourceLabel(filename, code){
 const attribution=origins[filename];
 if(!attribution)return coreFiles.has(filename)?'New AI-authored implementation; see validation notes':'Project contribution; see contribution credit';
 const {mode,author,license,url,revision,notice}=attribution;
 const fields=[author,license,url,revision,notice];
 if(!['adapted','third-party data'].includes(mode)||fields.some(v=>typeof v!=='string'||!v.trim()||/[\r\n]/.test(v))
    ||!/^https:\/\//.test(url)||!/^([a-f0-9]{40}|[a-f0-9]{64})$/.test(revision)||!code.includes(notice))
  throw Error('Missing or invalid per-source attribution for '+filename);
 return `${mode} from ${author} (${license}); ${url} @ ${revision}; license notice in source`;
}

const records=[];let year=0,day=0;
for(const line of read('data/guide.txt').split(/\r?\n/)){
 if(!line.trim()||line.startsWith('#'))continue;
 if(/^\d{4}$/.test(line)){year=+line;day=0;continue}
 const [title,p1,a1,p2,a2,...extra]=line.split('|');if(!a2||extra.length)throw Error('Invalid guide line: '+line);
 day++; records.push({year,day,title,url:`https://adventofcode.com/${year}/day/${day}`,parts:[{number:1,problem:p1,approach:a1,files:[]},{number:2,problem:p2,approach:a2,files:[],ceremony:/No second computational/.test(a2)}]});
}
for(const r of records){const d=details[`${r.year}-${r.day}`]||{};r.story=d.story||null;for(const p of r.parts){p.example=d.examples?.[p.number]||null;p.explanation=d.explanations?.[p.number]||null;}}
const key=(y,d)=>records.find(x=>x.year===+y&&x.day===+d);
const pad=n=>String(n).padStart(2,'0');
function add(y,d,p,lang,code,origin){const r=key(y,d);if(!r)throw Error(`Missing guide for ${y}/${d}`);const override=`data/overrides/${y}-${d}-${p}.${lang}`;if(fs.existsSync(path.join(root,override))){code=read(override);origin='Corrected implementation; original retained in source-original';}const [label,ext]=languages[lang];const filename=lang==='java'?'Solution.java':`solution.${ext}`; const file=`${y}/day-${pad(d)}/part-${p}/${label.replaceAll('+','p').toLowerCase()}/${filename}`;const part=r.parts[p-1];if(!part||part.ceremony)throw Error(`Noncomputational or unknown part: ${y}/${d}/${p}`);if(part.files.some(f=>f.path===file))throw Error('duplicate '+file);const k=`${+y}-${+d}-${p}.${lang}`;
const contributors=Object.hasOwn(solutionCredits,k)?solutionCredits[k].map(a=>a.toLowerCase()):[];
allFiles.add(k);
if(contributors.length)usedCredits.add(k);
if(!coreFiles.has(k)&&!contributors.length)throw Error('Missing contributor credit in data/credits.json for '+k);
part.files.push({language:label,path:file,code:code.trim()+'\n',origin,contributors,foundingArchive:coreFiles.has(k)});}
const source=read('source-original/src/lib/aoc/solutions.ts');
for(const m of source.matchAll(/\b(py|js|ts|rs|cpp|java)\((\d{4}),\s*(\d+),\s*([12]),\s*`((?:\\[\s\S]|[^`])*)`\)/g)){
 // Decode the literal escapes exactly as the original JS template parser did, without executing any uploaded code.
 const code=m[5].replace(/\\(\\|n|r|t|`|\$)/g,(_,x)=>({n:'\n',r:'\r',t:'\t'}[x]??x));add(m[2],m[3],+m[4],m[1],code,'Preserved from uploaded React archive');
}
for(const filename of fs.readdirSync(path.join(root,'source-original/solutions/2026'))){const match=filename.match(/^day(\d+)-part([12])\.js$/);if(!match)continue;const d=+match[1],p=+match[2];
 let code=read(`source-original/solutions/2026/day${d}-part${p}.js`),origin='Preserved from uploaded static archive';
 const fix=`data/fixes/2026-${d}-${p}.js`;if(fs.existsSync(path.join(root,fix))){code=read(fix);origin='Corrected from uploaded static archive';}
 add(2026,d,p,'js',code,origin);
}
// Optional independent implementations. Filename YEAR-DAY-PART.ext.
if(fs.existsSync(path.join(root,'data/new-code')))for(const filename of fs.readdirSync(path.join(root,'data/new-code'))){const m=filename.match(/^(\d{4})-(\d+)-([12])\.(py|js|ts|rs|cpp|java)$/);if(!m){if(/^\d{4}-\d+-[12]\./.test(filename))throw Error('Unsupported solution language or invalid filename: '+filename);continue;}const code=read('data/new-code/'+filename);add(m[1],m[2],+m[3],m[4],code,importedSourceLabel(filename,code));}
for(const k of Object.keys(solutionCredits))if(!usedCredits.has(k))throw Error('Credit entry points to no implementation: '+k);
for(const k of coreFiles)if(!allFiles.has(k))throw Error('Baseline credit references a missing implementation: '+k);
function creditsLabel(f){
 return [f.foundingArchive?coreCredit+' (initial archive)':null,...f.contributors.map(a=>'@'+a)].filter(Boolean).join(', ');
}
const notes=new Map([...read('source-original/src/lib/aoc/catalog.ts').matchAll(/year:\s*(\d{4}),\s*day:\s*(\d+),\s*note:\s*"([^"]+)"/g)].map(m=>[`${m[1]}-${m[2]}`,m[3]]));
const files={}; const counts={};
const tags=[['Graph search',/BFS|Dijkstra|graph|DFS|path|clique|topolog/i],['Dynamic programming',/DP|memoiz|dynamic|recursion/i],['Simulation',/simulat|interpret|machine|iterate|VM/i],['Geometry',/coordinate|grid|polygon|Manhattan|rectangle|square/i],['Math',/modulo|congruence|formula|linear|modular|arithmetic/i],['Strings & parsing',/parse|string|digit|regex|character|pattern/i]];
function put(p,body){files[p]=body;write('solutions/'+p,body);}
const primary=['Python','JavaScript','C++'];
for(const r of records){
 for(const p of r.parts)p.files.sort((a,b)=>{const rank=f=>primary.includes(f.language)?primary.indexOf(f.language):primary.length;return rank(a)-rank(b)||a.language.localeCompare(b.language)});
 r.originalNote=notes.get(`${r.year}-${r.day}`)||null;r.tags=tags.filter(([,re])=>re.test(r.parts.map(p=>p.approach).join(' '))).map(([t])=>t);if(!r.tags.length)r.tags=['Algorithms'];
 const dir=`${r.year}/day-${pad(r.day)}`;
 const c=counts[r.year]??={days:0,computationalParts:0,codeParts:0,codeFiles:0,threeLanguageParts:0,verifiedThreeLanguageParts:0};c.days++;
 let md=`# ${r.year} · Day ${pad(r.day)}: ${r.title}\n\nRelease: ${version.display}\n\n## Original story and official problem\n${r.url}\n\nRead the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.\n`;
 md+=`\n## Story / challenge overview\n${r.story||'Task-based overview: '+r.parts[0].problem+' '+r.parts[1].problem}\n`;
 if(r.originalNote)md+=`\n## Original note from uploaded project\n${r.originalNote}\n`;
 for(const p of r.parts){if(!p.ceremony)c.computationalParts++;if(p.files.length)c.codeParts++;c.codeFiles+=p.files.length;if(!p.ceremony&&primary.every(l=>p.files.some(f=>f.language===l)))c.threeLanguageParts++;
 md+=`\n## Part ${p.number} — Problem\n${p.problem}\n\n### Proposed solution / implementation approach\n${p.approach}${p.explanation?'\n\n'+p.explanation:''}\n\n### Expected outcome\n${p.example||(p.ceremony?'Official event completion, not a numeric computation.':'Run the approach against your own puzzle input to obtain the requested answer.')}\n\n### Source code\n${p.files.length?p.files.map(f=>`- [${f.language}](${f.path.slice(dir.length+1)}) — ${f.origin}; Archive credit: ${creditsLabel(f)}`).join('\n'):p.ceremony?'Not applicable.':'Algorithm guide only; a runnable implementation is not included in this release.'}\n`;
 for(const f of p.files){const prefix=f.language==='Python'?'#':'//';const lines=[`${r.year} Day ${r.day} Part ${p.number}: ${r.title}`,`Original story: ${r.url}`,`Problem: ${p.problem}`,`Approach: ${p.approach}`,`Provenance: ${f.origin}`,...(f.contributors.length?[`Contribution credit: ${creditsLabel(f)}`]:[]),`Version: ${version.display}`].map(l=>`${prefix} ${l}`).join('\n');put(f.path,lines+'\n\n'+f.code);f.code=files[f.path];const v=verification[f.path];f.test=v&&v.sha256===createHash('sha256').update(f.code).digest('hex')?v:{status:'untested',message:'No matching runtime test result for this source revision.'};}
 if(!p.ceremony&&primary.every(l=>p.files.some(f=>f.language===l&&f.test.status==='sample-tested')))c.verifiedThreeLanguageParts++;
 if(p.files.length)md+=`\n### Runtime verification\n${p.files.map(f=>`- ${f.language}: ${f.test.status} — ${f.test.message}${f.test.cases?.map((c,i)=>`\n  - Case ${i+1}: expected ${c.expected}; actual ${c.actual}${c.arguments?.length?'; arguments: '+c.arguments.join(' '):''}`).join('')||''}`).join('\n')}\n`;
 }
 put(`${dir}/README.md`,md+'\n## Local input\nSave your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.\n');
}
for(const [y,c] of Object.entries(counts)){const list=records.filter(r=>r.year===+y);put(`${y}/README.md`,`# Advent of Code ${y}\n\n${version.display} · ${version.updated}\n\n${c.days} released days; ${c.computationalParts} computational parts with written approaches; ${c.codeParts} parts with runnable source files.\n\n${list.map(r=>`- [Day ${pad(r.day)} — ${r.title}](day-${pad(r.day)}/README.md)`).join('\n')}\n\nOfficial calendar: https://adventofcode.com/${y}\n`);put(`${y}/version.json`,JSON.stringify(version,null,2)+'\n');put(`${y}/LICENSE.txt`,'Project license; check source headers for any separate third-party notices.\n\n'+read('LICENSE'));}
write('data/catalog.js',`window.AOC_DATA = ${JSON.stringify({version,credits:{coreLabel:coreCredit,baselineRelease:'26.5'},records,counts,files})};\n`);
write('data/coverage.json',JSON.stringify(counts,null,2)+'\n');
console.log('Generated',records.length,'days,',Object.keys(files).length,'downloadable files');console.log(counts);
