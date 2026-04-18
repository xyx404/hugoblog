---
title: 题解：P11641 【MX-X8-T0】「TAOI-3」分数
date: 2025-01-31 18:23:00
tags: ["循环结构", "分支结构"]
categories: ["洛谷题解"]
---


![封面](https://fastly.jsdelivr.net/npm/xyx404blogphoto@1.2.53/P11641.webp)


{% link 洛谷文章链接,xyx404,https://www.luogu.com.cn/article/g7onnsui %}


## 思路：
语法题。

考点：循环结构和分支结构。

将两个批改结果的和分别存下来，如果第一次的和大于等于 $T$，则输出第二次批改结果的和，否则输出第一次批改结果的和。

## 代码：

```cpp
#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define itn int
#define ull unsigned long long 
int T=1;
int n; 
int a[15],b[15];
int main(){
	cin>>n>>T;
	LL sum1=0,sum2=0;
	for(int i=1;i<=n;i++)cin>>a[i],sum1+=a[i];
	for(int i=1;i<=n;i++)cin>>b[i],sum2+=b[i];
	if(sum1>=T)cout<<sum2<<"\n";
	else cout<<sum1<<"\n";
	return 0;
}
```
