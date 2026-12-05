// 2019 Day 7 Part 2: Amplification Circuit
// Original story: https://adventofcode.com/2019/day/7
// Problem: Maximize feedback loop signal.
// Approach: Use resumable VMs with queues, permute phases 5–9 until final halt.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require("node:fs");

class Intcode {
    constructor(program, values = []) {
        this.mem = new Map(program.map((v,i)=>[BigInt(i),v]));
        this.input = values.slice();
        this.pc = this.relative = 0n;
        this.halted = false;
    }
    get(a) {
        if(a<0n) throw Error("negative memory address");
        return this.mem.get(a)??0n;
    }
    resume() {
        if(this.halted) return ["halt"];
        for(;;) {
            const ins=this.get(this.pc);
            if(ins<0n) throw Error("negative instruction");
            const op=Number(ins%100n);
            const parameter=(n,write=false)=>{
                const mode=(ins/(10n**BigInt(n+1)))%10n;
                const value=this.get(this.pc+BigInt(n));
                if(mode===1n&&!write) return value;
                if(mode!==0n&&mode!==2n) throw Error("invalid parameter mode");
                const address=value+(mode===2n?this.relative:0n);
                if(address<0n) throw Error("negative memory address");
                return write?address:this.get(address);
            };
            switch(op) {
                case 1: case 2: case 7: case 8: {
                    const a=parameter(1),b=parameter(2);
                    this.mem.set(parameter(3,true),op===1?a+b:op===2?a*b:op===7?BigInt(a<b):BigInt(a===b));
                    this.pc+=4n;
                    break;
                }
                case 3: {
                    const address=parameter(1,true);
                    if(!this.input.length) return ["blocked"];
                    this.mem.set(address,this.input.shift());
                    this.pc+=2n;
                    break;
                }
                case 4: {
                    const value=parameter(1);
                    this.pc+=2n;
                    return ["output",value];
                }
                case 5: case 6: {
                    const condition=parameter(1),target=parameter(2);
                    this.pc=((condition!==0n)===(op===5))?target:this.pc+3n;
                    break;
                }
                case 9: this.relative+=parameter(1);this.pc+=2n;break;
                case 99: this.halted=true;return ["halt"];
                default: throw Error("unknown opcode "+op);
            }
        }
    }
}

function run(program,values) {
    const vm=new Intcode(program,values), outputs=[];
    for(;;) {
        const [state,value]=vm.resume();
        if(state==="halt") return outputs;
        if(state==="blocked") throw Error("program requested additional input");
        outputs.push(value);
    }
}

const program=fs.readFileSync("input.txt","utf8").trim().split(",").map(s=>BigInt(s));

const FEEDBACK=true;

function* permutations(a,i=0) {
    if(i===a.length) { yield a.slice();return; }
    for(let j=i;j<a.length;++j) {
        [a[i],a[j]]=[a[j],a[i]];
        yield* permutations(a,i+1);
        [a[i],a[j]]=[a[j],a[i]];
    }
}
function signal(phases) {
    if(!FEEDBACK) {
        let value=0n;
        for(const phase of phases) {
            const outputs=run(program,[phase,value]);
            if(outputs.length!==1) throw Error("serial amplifier must emit exactly one signal");
            [value]=outputs;
        }
        return value;
    }
    const amps=phases.map(v=>new Intcode(program,[v]));
    amps[0].input.push(0n);
    let last;
    for(;;) {
        let progress=false;
        for(let i=0;i<5;++i) {
            const amp=amps[i],wasHalted=amp.halted;
            const [state,value]=amp.resume();
            if(state==="output") {
                amps[(i+1)%5].input.push(value);
                if(i===4) last=value;
                progress=true;
            } else if(state==="halt") {
                progress ||= !wasHalted;
                if(i===4) {
                    if(last===undefined) throw Error("missing final amplifier output");
                    return last;
                }
            }
        }
        if(!progress) throw Error("feedback amplifiers deadlocked");
    }
}
let best;
for(const p of permutations(Array.from({length:5},(_,i)=>BigInt(i+(FEEDBACK?5:0))))) {
    const value=signal(p);
    if(best===undefined||value>best) best=value;
}
console.log(best.toString());
