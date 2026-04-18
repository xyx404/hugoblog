---
title: 题解：P10295 [CCC 2024 S1] Hat Circle
date: 2024-03-30 22:43:00
tags: ["数学"]
categories: ["洛谷题解"]
---

![封面](https://fastly.jsdelivr.net/npm/xyx404blogphoto@1.0.3/img/wenz/P10295.jpg)

## 思路：

通过画图可知编号为 $i$ 的人的正对面的人的编号为 $i+n/2$，前提是 $i$ 小于等于 $n$ 的一半。

{% image https://cdn.luogu.com.cn/upload/image_hosting/7a6jdljw.png %}

得知了编号为 $i$ 的人和他的正对面的人的编号就可以直接判断他们帽子的号码是不是相同的就可以了。

已提交测试。

## 完整代码：

```cpp
#include<bits/stdc++.h>
#define LL long long
#define CPPname using namespace std
CPPname;
LL n;
const int MAX=1000010;
LL a[MAX];
int main(){
    cin>>n;
    LL ans=0;
    for(int i=1;i<=n;i++)cin>>a[i];
    const int c=n/2;
    for(int i=1;i<=n/2;i++){
        if(a[i]==a[i+c])ans+=2;
        //cout<<i<<" "<<i+n/2<<" ";
    }

    cout<<ans;
    return 0;
}
```
