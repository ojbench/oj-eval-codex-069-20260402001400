#include <bits/stdc++.h>
#include "template.h"
using namespace sjtu;
int main(){
  resetMemory();
  MemoryBlock* block1 = allocate(256);
  bool c1 = (block1!=nullptr);
  bool c2 = block1 && !(block1->size < 256);
  bool c3 = block1 && (!block1->is_free == false);
  std::cout<<"block1="<<(void*)block1<<" size="<<(block1?block1->size:-1)
           <<" is_free="<<(block1?block1->is_free:-1)
           <<" c1="<<c1<<" c2="<<c2<<" c3="<<c3<<"\n";
}
