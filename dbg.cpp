#include <bits/stdc++.h>
#include "template.h"
using namespace sjtu;
int main(){
  resetMemory();
  auto b=allocate(256);
  std::cout<<"b="<<(void*)b<<" size="<<(b?b->size:-1)<<" is_free="<<(b?b->is_free:2)<<" next="<<(void*)(b?b->next:nullptr)<<"\n";
  return 0;
}
