// 2020 Day 4 Part 1: Passport Processing
// Original story: https://adventofcode.com/2020/day/4
// Problem: Count passports containing required fields.
// Approach: Split blank-line records and test required key subset.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
function valid(p){if(!['byr','iyr','eyr','hgt','hcl','ecl','pid'].every(k=>p[k]!==undefined))return false;if(PART===1)return true;const yr=(k,a,b)=>/^\d{4}$/.test(p[k])&&Number(p[k])>=a&&Number(p[k])<=b,h=p.hgt.match(/^(\d+)(cm|in)$/);return yr('byr',1920,2002)&&yr('iyr',2010,2020)&&yr('eyr',2020,2030)&&h&&(h[2]==='cm'?+h[1]>=150&&+h[1]<=193:+h[1]>=59&&+h[1]<=76)&&/^#[0-9a-f]{6}$/.test(p.hcl)&&/^(amb|blu|brn|gry|grn|hzl|oth)$/.test(p.ecl)&&/^\d{9}$/.test(p.pid);}console.log(text.split(/\r?\n\s*\r?\n/).map(b=>Object.fromEntries(b.split(/\s+/).map(s=>s.split(':')))).filter(valid).length);
