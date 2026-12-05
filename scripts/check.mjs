import fs from 'node:fs';import path from 'node:path';import vm from 'node:vm';import assert from 'node:assert/strict';import {fileURLToPath} from 'node:url';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');const read=p=>fs.readFileSync(path.join(root,p),'utf8');const ctx={window:{},TextEncoder,Blob};vm.createContext(ctx);vm.runInContext(read('data/catalog.js'),ctx);vm.runInContext(read('assets/zip.js'),ctx);const d=ctx.window.AOC_DATA;const ids=new Set();for(const r of d.records){assert(!ids.has(`${r.year}-${r.day}`));ids.add(`${r.year}-${r.day}`);assert(r.title&&r.url&&r.parts.length===2);for(const p of r.parts){assert(p.problem&&p.approach);for(const f of p.files)assert.equal(f.code,d.files[f.path])}assert(d.files[`${r.year}/day-${String(r.day).padStart(2,'0')}/README.md`]);}for(const [p,text] of Object.entries(d.files))assert.equal(read('solutions/'+p),text);for(const [y,c] of Object.entries(d.counts)){const days=d.records.filter(r=>r.year===+y);assert.equal(days.length,c.days);assert.equal(days.filter(r=>r.parts.some(p=>!p.problem)).length,0);for(let i=0;i<days.length;i++)assert.equal(days[i].day,i+1);}assert.equal(d.version.display,JSON.parse(read('version.json')).display);for(const names of [[Object.keys(d.counts)[0]],Object.keys(d.counts).slice(0,2),Object.keys(d.counts)]){const chosen=Object.fromEntries(Object.entries(d.files).filter(([p])=>names.includes(p.split('/')[0])));const zip=ctx.window.AOCZip.create(chosen,d.version.updated);assert(zip.size>0);assert.equal(new DataView(await zip.arrayBuffer()).getUint32(0,true),0x04034b50);}console.log(`PASS: ${d.records.length} distinct days, ${Object.keys(d.files).length} matching files, year counts, version and ZIP signatures.`);


const latest = d.records.reduce((a,b)=> b.year>a.year || (b.year===a.year && b.day>a.day) ? b : a);
assert.equal(d.version.releaseYear, latest.year, 'version release year differs from newest included puzzle');
assert.equal(d.version.releaseDay, latest.day, 'version release day differs from newest included puzzle');
assert(/^\d{4}-\d{2}-\d{2}$/.test(d.version.updated), 'missing separate last-updated calendar date');
const releaseInventory = JSON.parse(read('data/released-inventory.json'));
assert.deepEqual(Object.keys(d.counts).sort(),Object.keys(releaseInventory.years).sort(),'catalog years differ from released inventory');
for (const [year, days] of Object.entries(releaseInventory.years))
  assert.equal(d.counts[year].days,days,`catalog day count differs from released inventory: ${year}`);
const ceremonies = [];
for (const r of d.records) for (const p of r.parts)
  if (p.ceremony) ceremonies.push(`${r.year}/${r.day}/${p.number}`);
assert.deepEqual(ceremonies.sort(),[...releaseInventory.ceremonialParts].sort(),'ceremonial exclusions differ from audited inventory');
const primary = ['Python', 'JavaScript', 'C++'];
const gaps = { missing: [], primaryUnverified: [], preservedMissing: [], additionalUnverified: [], stories: [], examples: [], explanations: [] };
const preserved = JSON.parse(read('data/preserved-files.json'));
assert(Array.isArray(preserved.extraLanguages), 'missing preserved source manifest');
for (const path of preserved.extraLanguages) if (!Object.hasOwn(d.files,path)) gaps.preservedMissing.push(path);
const isVerified = (f) => f?.test?.status === 'sample-tested'
  && !!f.test.run_started_utc && !f.test.last_attempt && Array.isArray(f.test.cases)
  && f.test.cases.length > 0 && f.test.cases.every(c => c.expected === c.actual && /^[a-f0-9]{64}$/.test(c.input_sha256 || ''));
for (const r of d.records) {
  const day = `${r.year}/${r.day}`;
  if (!r.story?.trim()) gaps.stories.push(day);
  for (const p of r.parts.filter(p => !p.ceremony)) {
    const part = `${day}/${p.number}`;
    for (const language of primary) {
      const f = p.files.find(f => f.language === language);
      if (!f) gaps.missing.push(`${part} ${language}`);
      else if (!isVerified(f)) gaps.primaryUnverified.push(f.path);
    }
    for (const f of p.files.filter(f => !primary.includes(f.language))) {
      if (!isVerified(f)) gaps.additionalUnverified.push(f.path);
    }
    if (!p.example?.trim()) gaps.examples.push(part);
    if (!p.explanation?.trim()) gaps.explanations.push(part);
  }
}
const summary = Object.fromEntries(Object.entries(gaps).map(([k,rows]) => [k,rows.length]));
console.log('Completion gates:', JSON.stringify(summary));
if (process.argv.includes('--complete') && Object.values(summary).some(Boolean)) {
  console.error('FAIL: full release requirements have not been met.');
  for(const [group,rows] of Object.entries(gaps)) if (rows.length) console.error(`${group}: ${rows.slice(0,8).join(', ')}${rows.length>8?' …':''}`);
  process.exitCode=1;
}
