## A Local Server

- For now only works in one html file

- If you want a hot reaload compile the suport/reload.c and have cserver in your path

- Just a side porject nothing fancy but it is pretty cool, you can make a better project with this base

- Only work on linux because fuck microslop lol

- The sockets connections is using IPV4 and TCP

- Default HOST:PORT is localhost:6767 you can change in include/fynet.h

### Compile
```bash
    make release
    ./cserver [file.html]

    gcc -Wall -Wextra -O3 -DNDEBUG suport/reload.c -o relserver (if you want the hot reload stuff)

    ./relserver [file.html]

    mv cserver ~/.local/bin (if you want in your PATH)
```
