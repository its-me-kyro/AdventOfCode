/** Integration tests for credit validation, in a disposable copy. */
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const source=fileURLToPath(new URL('../',import.meta.url));
const fixture=fs.mkdtempSync(path.join(os.tmpdir(),'cce-credits-'));
const at=(...paths)=>path.join(fixture,...paths);
const read=p=>fs.readFileSync(at(p),'utf-8');
const write=(p,text)=>fs.writeFileSync(at(p),text);
const actual=JSON.parse(fs.readFileSync(path.join(source,'data/credits.json'),'utf-8'));
const credit=patch=>write('data/credits.json',JSON.stringify({...actual,...patch}));
function build(error){
 const r=spawnSync(process.execPath,['scripts/build.mjs'],{cwd:fixture,encoding:'utf8'});
 if(r.error)throw r.error;
 if(error){assert.notEqual(r.status,0);assert.match(r.stderr,error);}
 else assert.equal(r.status,0,r.stderr);
}
try{
 for(const filename of ['version.json','LICENSE'])fs.copyFileSync(path.join(source,filename),at(filename));
 for(const directory of ['scripts','data'])fs.mkdirSync(at(directory));
 fs.copyFileSync(path.join(source,'scripts/build.mjs'),at('scripts/build.mjs'));
 for(const item of ['guide.txt','details.json','provenance.json','code-tests.json','initial-credit-files.json'])
  fs.copyFileSync(path.join(source,'data',item),at('data',item));
 for(const dir of ['source-original','data/new-code','data/overrides','data/fixes'])
  if(fs.existsSync(path.join(source,dir)))fs.cpSync(path.join(source,dir),at(dir),{recursive:true});
 const baseKey='2020-15-1.py';
 const guide=read('data/guide.txt').trimEnd();
 const occupied=new Set(guide.split(/\r?\n/).filter(line=>/^\d{4}$/.test(line.trim())).map(line=>Number(line)));
 let year=9999;
 while(year>2015&&occupied.has(year))year--;
 assert(!occupied.has(year),'no unused test year found');
 const optionalKey=`${year}-1-1.ts`;
 const fixtureFile=at('data/new-code',optionalKey);
 assert(!fs.existsSync(fixtureFile),'synthetic puzzle unexpectedly exists');
 credit({});build();
 const base='solutions/2020/day-15/part-1/python/solution.py';
 const baseline=read(base);
 credit({[baseKey]:['fixture-contributor','FIXTURE-CONTRIBUTOR']});build(/Invalid credit entry/);
 credit({[baseKey]:['../unexpected']});build(/Invalid credit entry/);
 credit({[optionalKey]:['fixture-contributor']});build(/no implementation/);
 write('data/guide.txt',guide+`\n\n${year}\nCredit test fixture|Synthetic Part 1|Fixture approach|Synthetic Part 2|Fixture approach\n`);
 fs.writeFileSync(fixtureFile,'// Synthetic schema fixture; not a puzzle solution.\n');
 credit({});build(new RegExp(`Missing contributor credit.*${year}-1-1\\.ts`));
 credit({[optionalKey]:['Fixture-Contributor','coauthor-fixture']});build();
 const catalog=JSON.parse(read('data/catalog.js').slice('window.AOC_DATA = '.length).trimEnd().slice(0,-1));
 const r=catalog.records.find(r=>r.year===year&&r.day===1);
 const f=r.parts[0].files.find(f=>f.language==='TypeScript');
 assert.deepEqual(f.contributors,['fixture-contributor','coauthor-fixture']);
 assert(!f.foundingArchive);
 assert.match(f.code,/Contribution credit: @fixture-contributor, @coauthor-fixture/);
 assert.match(f.origin,/Project contribution/);
 assert.equal(f.test.status,'untested');
 assert.equal(read(base),baseline,'unchanged baseline code must keep its runtime evidence');
 assert.match(read(`solutions/${year}/day-01/README.md`), /@fixture-contributor, @coauthor-fixture/);
 console.log('PASS contributor schema: baseline preserved, missing/invalid/orphan credits rejected, coauthor attribution rendered into generated metadata and source');
}finally{
 fs.rmSync(fixture,{recursive:true,force:true});
}
