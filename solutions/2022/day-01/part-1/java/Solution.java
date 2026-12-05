// 2022 Day 1 Part 1: Calorie Counting
// Original story: https://adventofcode.com/2022/day/1
// Problem: Find highest elf calorie total.
// Approach: Split groups at blank lines and sum each.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String text = Files.readString(Path.of("input.txt")).trim();
        long best = 0;
        for (String block : text.split("\\R\\R")) {
            long sum = 0;
            for (String line : block.split("\\R")) if (!line.isBlank()) sum += Long.parseLong(line.trim());
            if (sum > best) best = sum;
        }
        System.out.println(best);
    }
}
