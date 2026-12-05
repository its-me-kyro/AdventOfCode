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
