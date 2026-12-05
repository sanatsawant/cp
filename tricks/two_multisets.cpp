
using ll=long long;
multiset<ll> left,right;
int k;
ll leftsum=0;

void balance(){

    // Move the largest elements of left to right
    // until left contains at most k elements
    while(left.size()>k){
        auto it=prev(left.end());
        leftsum-=*it;
        right.insert(*it);
        left.erase(it);
    }

    // Move the smallest elements of right to left
    // until left contains k elements or right becomes empty
    while(left.size()<k && right.size()){
        auto it=right.begin();
        leftsum+=*it;
        left.insert(*it);
        right.erase(it);
    }

    // Maintain ordering: max(left) <= min(right)
    // Swap the largest element of left with the smallest of right
    while(left.size() && right.size() && *(prev(left.end())) > *(right.begin())){
        auto l=prev(left.end());
        auto h=right.begin();

        leftsum+=*h;
        leftsum-=*l;

        left.insert(*h);
        right.insert(*l);

        left.erase(l);
        right.erase(h);
    }
}

// Insert x into left, then rebalance both sets
void add(int x){
    left.insert(x);
    leftsum+=x;
    balance();
}

// Remove one occurrence of x from whichever set contains it
void rem(int x){
    auto it=left.find(x);
    if(it!=left.end()){
        leftsum-=*it;
        left.erase(it);
    }
    else{
        auto it=right.find(x);
        right.erase(it);
    }

    balance();
}
