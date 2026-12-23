Build with `gcc -Wall -Wextra -O2 main.c -o demo -lm` succeeded. One local run produced:

```text
Aligned tiled and naive results match
Matrix size: 128x128, tile size: 32, repeats: 10
Naive average: 0.002081 s
Tiled average: 0.001451 s
```

The match check is the correctness result. The times are from that single run on one machine and will change on other hardware or compiler settings.
