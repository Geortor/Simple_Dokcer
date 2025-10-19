#include <stdio.h>
#include "fcgi_stdio.h"


int main () {

while (FCGI_Accept() >= 0) {
  printf("Content-Type: text/html\n\n<h1>Hello World</h1>");
 
}
return 0;
}
