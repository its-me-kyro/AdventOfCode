// 2020 Day 1 Part 2: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find three entries totaling 2020.
// Approach: Fix one value and run two-sum on remaining values.
// Provenance: Corrected implementation; original retained in source-original
// Version: 26.5.1

const fs = require('node:fs');
const nums = fs.readFileSync('input.txt','utf8').trim().split(/\s+/).map(Number);
outer: for (let i=0; i<nums.length; i++) {
  const seen=new Set();
  for (let j=i+1;j<nums.length;j++) {
    const c=2020-nums[i]-nums[j];
    if (seen.has(c)) { console.log(nums[i]*nums[j]*c); break outer; }
    seen.add(nums[j]);
  }
}
