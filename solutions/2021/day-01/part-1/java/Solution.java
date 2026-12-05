// 2021 Day 1 Part 1: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases in depth readings.
// Approach: Compare adjacent values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String[] lines = Files.readString(Path.of("input.txt")).trim().split("\\R");
        int count = 0;
        long prev = Long.parseLong(lines[0].trim());
        for (int i = 1; i < lines.length; i++) {
            long cur = Long.parseLong(lines[i].trim());
            if (cur > prev) count++;
            prev = cur;
        }
        System.out.println(count);
    }
}
