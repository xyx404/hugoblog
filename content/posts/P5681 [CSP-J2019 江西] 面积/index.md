---
title: 题解：P5681 [CSP-J2019 江西] 面积
date: 2024-12-23 19:24:00
tags: ["顺序结构"]
categories: ["洛谷题解","CSP J 入门级"]
---


### [题目](https://www.luogu.com.cn/problem/P5681)


## 思路：

语法题。

考虑对于 $100\%$ 的数据，$1\le a,b,c \le 10^9$，由此需要使用 `long long`。

正方形的面积为边长乘边长。

长方形的面积为长乘宽。

在输入并计算好面积后判断哪个大就可以了。


## 代码：

```cpp
#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define itn int
#define ull unsigned long long
LL a,b,c;
int main(){
	cin>>a>>b>>c;
	a*=a;
	b*=c;
	if(a>b)cout<<"Alice";
	else cout<<"Bob";
	return 0;
}
```
