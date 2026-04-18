---
title: 题解：CF2010B Three Brothers
date: 2024-10-07 19:30:00
tags: ["顺序结构"]
categories: ["洛谷题解","CodeForces"]
---

[洛谷题目传送门](https://www.luogu.com.cn/problem/CF2010B)。   
[CF题目传送门](https://codeforces.com/problemset/problem/2010/B)。   
[洛谷专栏传送门](https://www.luogu.com.cn/article/ioemb9wi)。
   
## 题意：
三兄弟约定见面，大哥编号为 $1$，中弟编号为 $2$，小弟编号为 $3$。

到了开会时间，其中一个兄弟迟到了。

给出准时到达的两个兄弟的编号，你需要确定迟到的那个兄弟的编号。

## 思路：
输入的是两个准时到达的，那么没有在输入里出现的就是迟到的。

## 代码：

```cpp
#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define itn int
#define ull unsigned long long
int a[4];
int main(){
	int x,y;cin>>x>>y;
	a[x]=a[y]=1;
	if(!a[1])cout<<1;
	else if(!a[2])cout<<2;
	else cout<<3;
	return 0;
}

```
[AC 记录](https://codeforces.com/contest/2010/submission/284768697)。
