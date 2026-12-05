// 2020 Day 1 Part 1: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find two entries totaling 2020 and multiply.
// Approach: Scan values using complement hash set.
// Provenance: Corrected implementation; original retained in source-original
// Version: 26.5.1

import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        Set<Long> seen=new HashSet<>();
        for (String s:Files.readString(Path.of("input.txt")).trim().split("\\s+")) {
            long n=Long.parseLong(s);
            if(seen.contains(2020-n)) { System.out.println(n*(2020-n)); return; }
            seen.add(n);
        }
    }
}
