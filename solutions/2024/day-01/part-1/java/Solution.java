// 2024 Day 1 Part 1: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Sum distances between sorted location lists.
// Approach: Sort each column and sum paired absolute differences.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        List<Long> left = new ArrayList<>(), right = new ArrayList<>();
        for (String line : Files.readString(Path.of("input.txt")).split("\\R")) {
            if (line.isBlank()) continue;
            String[] p = line.trim().split("\\s+");
            left.add(Long.parseLong(p[0]));
            right.add(Long.parseLong(p[1]));
        }
        Collections.sort(left);
        Collections.sort(right);
        long total = 0;
        for (int i = 0; i < left.size(); i++) total += Math.abs(left.get(i) - right.get(i));
        System.out.println(total);
    }
}
