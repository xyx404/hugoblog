---
title: 题解：P10372 [AHOI2024 初中组] 家庭作业
date: 2024-04-21 16:30:00
tags: ["模拟"]
categories: ["洛谷题解"]
---

![封面](https://fastly.jsdelivr.net/npm/xyx404blogphoto@1.0.3/img/wenz/P10372.jpg)


## 思路：
按照题目模拟，题目要求我们判断加法等式是否成立。

那么如何输入，可以先输入一个数字，再输入字符，再输入数字，再输入字符，再输入数字，然后判断第一个数字加第二个数字是否等于第三个数字就可以了。

## 代码：
```cpp
#include<bits/stdc++.h>
using namespace std;
int T,a,b,c;
int main(){
	cin>>T;char fuh;
	while(T--){
		cin>>a>>fuh>>b>>fuh>>c;
		if(a+b!=c)cout<<"Wrong!\n";
		else cout<<"Right!\n";
	}
	return 0;
}

```
