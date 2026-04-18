---
title: 题解：UVA11577 Letter Frequency
date: 2025-08-24 16:28:00
tags: ["字符串"]
categories: ["洛谷题解", "UVA"]
---


![封面](https://fastly.jsdelivr.net/npm/xyx404blogphoto@1.2.62/UVA11577.jpg)


{% link 洛谷文章链接,xyx404,https://www.luogu.com.cn/article/m2xb6vwa %}

## 简要题意
给出多组字符串，你需要输出每个字符串中出现次数最多的字母（小写输出），如果有多个，则按字典序输出。

输入可能包含大写字母，但是也要计入字母输出次数。

字符串中间可能有空格。


## 思路

因为字符串中间可能有空格，所以我们需要整行输入，使用 `getlline`。

考虑使用 `map` 作为桶。

把字符串的字母全部放进桶中。

处理完字符串后找到出现次数最多的字母，最后按字典序输出。


## 代码
```cpp
#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define itn int
#define ull unsigned long long
int T;
string s;
int main(){
    //ios::sync_with_stdio(0);
    //cin.tie(0);cout.tie(0); 这个注释删了就不能用 getchar() 了
    cin>>T;
    getchar();
    while(T--){
        getline(cin,s);
        //cout<<s<<"\n";
        unordered_map<char,int>mp;
        for(int i=0;i<s.size();i++){
            if(s[i]<='z'&&s[i]>='a')mp[s[i]]++;
            if(s[i]<='Z'&&s[i]>='A')mp[s[i]-'A'+'a']++;
        }
        int maxx=0;
        for(char i='a';i<='z';i++){
            maxx=max(maxx,mp[i]);
        }
        for(char i='a';i<='z';i++){
            if(mp[i]==maxx)cout<<i;
        }
        cout<<"\n";
    }
    return 0;
}




/*
｀　　　　　　　　　　　　　　　　　　　　　　　４　　　　０００　　　　　　４
　　　　　　　　　　　　　　　　　　　　　　　４４　　　０　　　０　　　　４４
ｘ　　　ｘ　　ｙ　　　ｙ　　ｘ　　　ｘ　　　　４４　　　０　　　０　　　　４４
ｘ　　　ｘ　　ｙ　　　ｙ　　ｘ　　　ｘ　　　４　４　　　０　　　０　　　４　４
　ｘ　ｘ　　　ｙ　　　ｙ　　　ｘ　ｘ　　　　４　４　　　０　　　０　　　４　４
　　ｘ　　　　　ｙ　ｙ　　　　　ｘ　　　　４　　４　　　０　　　０　　４　　４
　ｘ　ｘ　　　　ｙ　ｙ　　　　ｘ　ｘ　　　４４４４４　　０　　　０　　４４４４４
ｘ　　　ｘ　　　　ｙ　　　　ｘ　　　ｘ　　　　　４　　　０　　　０　　　　　４
ｘ　　　ｘ　　　　ｙ　　　　ｘ　　　ｘ　　　　　４　　　　０００　　　　　　４
　　　　　　　ｙｙ
*/
```
