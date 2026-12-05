// 2024 Day 1 Part 2: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Calculate similarity score.
// Approach: Count right-column frequencies and sum each left value times its frequency.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        List<Long> left = new ArrayList<>();
        Map<Long, Long> counts = new HashMap<>();
        for (String line : Files.readString(Path.of("input.txt")).split("\\R")) {
            if (line.isBlank()) continue;
            String[] p = line.trim().split("\\s+");
            left.add(Long.parseLong(p[0]));
            long b = Long.parseLong(p[1]);
            counts.put(b, counts.getOrDefault(b, 0L) + 1);
        }
        long total = 0;
        for (long n : left) total += n * counts.getOrDefault(n, 0L);
        System.out.println(total);
    }
}
