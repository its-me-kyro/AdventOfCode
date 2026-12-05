// 2023 Day 1 Part 1: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Sum two-digit calibration values from first and last numeric digit.
// Approach: Extract digits per line and combine endpoints.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        long total = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\R")) {
            int first = -1, last = -1;
            for (int i = 0; i < line.length(); i++) {
                char c = line.charAt(i);
                if (c >= '0' && c <= '9') {
                    if (first < 0) first = c - '0';
                    last = c - '0';
                }
            }
            if (first >= 0) total += first * 10L + last;
        }
        System.out.println(total);
    }
}
