---
title: 高速ハッシュマップ
documentation_of: //fast_hashmap.hpp
library_category: data_structure/associative
---

`std::unordered_map` の主要な操作を備えた競技プログラミング向けハッシュマップです。オープンアドレス法と Backward Shift Deletion を使用し、整数・複合型のキーに対応します。**挿入・削除で他の要素へのイテレータ・参照・ポインタが無効化されることがあります。**

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "fast_hashmap.hpp"
int main(){
    FastHashMap<long long,int> mp;
    mp.reserve(200000);
    ++mp[42];
    mp.try_emplace(7,3);
    assert(mp.at(42)==1 && mp.contains(7));
    mp.erase(7);
    for(auto& [k,v]:mp) ++v;
    assert(mp.get(42,-1)==2);
    assert(mp.get(9)==0 && mp.get(9,-1)==-1);
    assert(mp.size()==1);  // 9 は挿入されない
    mp.clear();  // 容量を維持
    assert(mp.empty());
    ++mp[7];
    mp.reset();  // 容量も解放
    assert(mp.empty());
    FastHashMap<array<int,3>,int> a;
    FastHashMap<vector<int>,int> b;
    ++a[{1,2,3}]; ++b[{1,2,3}];
    assert(a.size()==1 && b.size()==1);
}
```

現在の要素数を $n$、バケット数を $M$、入力範囲の長さを $k$ とします。ハッシュ・等値比較・要素の構築、移動、破棄を定数時間とし、ハッシュ値が十分分散する場合の期待計算量を記載します。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `FastHashMap<Key,T,Hash>()` | 空のマップを作る | $$O(1)$$ |
| `FastHashMap<Key,T,Hash>(n, h=Hash{})` | n 要素分の容量を確保した空のマップを作る | $$O(n+1)$$ |
| `FastHashMap(first,last)`, `FastHashMap({{key,value},...})` | 範囲・初期化リストから構築。重複キーは最初の値を保持 | 期待償却 $$O(k+1)$$ |
| コピー構築・コピー代入 | マップをコピーする | $$O(M)$$（代入は旧領域の破棄も含む） |
| ムーブ構築 | マップを移動する | $$O(1)$$ |
| ムーブ代入 | マップを移動する | 旧領域の破棄に依存 |
| 初期化リスト代入 | 内容を指定の要素に置き換える | 期待 $$O(M+k)$$ |
| `mp[key]` | 値への `T&`。未登録なら値初期化して挿入 | 期待償却 $$O(1)$$ |
| `mp.get(key)`, `mp.get(key,fallback)` | 挿入せずに値を `T` で返す。未登録ならそれぞれ `T{}`、`fallback` | 期待 $$O(1)$$ |
| `mp.at(key)` | 値への参照。未登録なら `out_of_range` | 期待 $$O(1)$$ |
| `mp.find(key)` | 要素のイテレータ。未登録なら `end()` | 期待 $$O(1)$$ |
| `mp.contains(key)` | 登録済みなら `true` | 期待 $$O(1)$$ |
| `mp.count(key)` | 0 または 1 を `size_t` で返す | 期待 $$O(1)$$ |
| `mp.insert(value)` | `pair<const Key,T>` などを挿入。既存値は保持 | 期待償却 $$O(1)$$ |
| `mp.insert(first,last)`, `mp.insert({{key,value},...})` | 複数要素を挿入 | 期待償却 $$O(k)$$ |
| `mp.emplace(args...)` | 要素を構築して挿入。既存値は保持 | 期待償却 $$O(1)$$ |
| `mp.try_emplace(key,args...)` | 未登録の場合だけ値を構築して挿入 | 期待償却 $$O(1)$$ |
| `mp.insert_or_assign(key,value)` | 未登録なら挿入、登録済みなら値を上書き | 期待償却 $$O(1)$$ |
| `mp.erase(key)` | キーを削除し、削除数 0 または 1 を返す | 期待 $$O(1)$$ |
| `mp.erase(it)` | 指定要素を削除し、有効なイテレータまたは `end()` を返す。走査の継続には使わない | 最悪 $$O(M)$$ |
| `mp.begin()`, `mp.cbegin()` | 最初の要素。空なら `end()` 相当 | 最悪 $$O(M)$$ |
| `mp.end()`, `mp.cend()` | 終端イテレータ | $$O(1)$$ |
| `++it`, `it++` | 次の要素へ進む | 最悪 $$O(M)$$、全走査 $$O(M)$$ |
| `mp.size()`, `mp.empty()` | 要素数 `size_t`、空判定 `bool` | $$O(1)$$ |
| `mp.clear()` | 全削除して容量を維持 | $$O(M)$$、空なら $$O(1)$$ |
| `mp.reset()` | 全削除してバケット領域も解放。ハッシュ関数の設定は維持 | 最悪 $$O(M)$$。要素の破棄が自明ならバケット走査なし |
| `mp.reserve(k)` | k 要素分以上の容量を確保。縮小しない | 拡張時は期待 $O(M+k)$、不要なら $O(1)$ |
| `mp.swap(other)`, `swap(mp,other)` | 内容とハッシュ関数を交換 | $$O(1)$$ |
| `mp.hash_function()` | 使用中のハッシュ関数のコピーを返す | $$O(1)$$ |

単一要素の `insert`、`emplace`、`try_emplace`、`insert_or_assign` は `pair<iterator,bool>` を返します。`bool` は新規挿入されたかどうかを表します。`find`、`at`、`begin`、`end` は const オーバーロードがあります。

`get` は const なマップでも使えます。戻り値はコピーなので、`T` はコピー構築可能である必要があります。`get(key)` では `T{}` で初期化できることも必要です。大きな値のコピーを避けたい場合は `find` でイテレータを取得してください。

## 容量の使い分け

同じ規模で繰り返し使う場合は `clear()`、次に使う要素数が大幅に減る場合は `reset()` が適しています。大きな表を一度作ると、その後は 1 要素しかなくても `clear()` や全走査のたびに $M$ バケットを処理します。`reserve(0)` では縮小できません。

`pair<const Key,T>` が 16 バイト以下でコピー構築と破棄がともに自明な場合、先に 2 要素以上を `reserve` しなければ、最初の 1 要素をマップ本体に保持します。異なるキーが 2 個になると動的にバケットを確保します。削除で 1 要素に戻っても自動では縮小しません。

`reset()` の直後は動的に確保したバケットがない空の状態です。再び挿入すると必要に応じて領域を確保します。`pair<const Key,T>` が自明に破棄できる型（例：キーと値がともに `long long`）なら、`reset()` とマップの破棄では各要素の破棄処理と管理配列の初期化を省きます。それ以外の型では生存中の要素を破棄するため全バケットを走査します。

## テンプレート引数・キーの型

`FastHashMap<Key,T,Hash=HashMapDefaultHash<Key>>` の `Key` はコピー構築可能で `==` により比較できる型、`T` は利用する操作に応じて構築・移動・代入できる型です。キーはイテレータから変更できません（`value_type = pair<const Key,T>`）。`Hash` は `const Key&` から `size_t` 相当の値を返し、同値のキーに同じハッシュ値を返す必要があります。カスタムの等値比較関数は指定できません。要素の移動・コピーやハッシュが削除途中で例外を投げる用途は想定していません。

デフォルトでは次の型をハッシュ関数の指定なしで使えます。

- 64 bit 以下の整数型、列挙型、浮動小数点型
- `string`、`string_view`、`bitset<N>` など `std::hash` 対応型
- `pair`、`tuple`、`array`、`vector`（`vector<bool>` を含む）とそれらの入れ子

`__int128` の上位 64 bit はデフォルトの整数ハッシュに反映されないため、128 bit 整数をキーにする場合は独自ハッシュを指定してください。文字列や配列などでは、ハッシュ計算・比較・コピー等のコストも計算量に加わります。

## 無効化に関する注意

- 新規挿入、成功した削除、容量拡張、代入、`swap`、`clear`、`reset` の後は、以前取得したイテレータ・参照・ポインタを再利用しないでください。
- 検索、既存キーへの `operator[]`、既存値の更新、挿入・削除に失敗した場合は要素を移動しません。
- `erase(it)` の戻り値は削除後の位置から走査した結果です。全要素を一度ずつ訪れる保証がないため、走査中の削除は避けてください。

走査中に削除したい場合は、削除対象のキーを先に集めます。

```cpp
vector<long long> del;
for(const auto& [k,v]:mp) if(v==0) del.push_back(k);
for(auto k:del) mp.erase(k);
```

## 乱択 seed

デフォルトのハッシュは実行時 seed 付きの SplitMix64 を使用します。Codeforces 等での事前に固定された衝突入力への対策になりますが、最悪計算量を保証するものではありません。デバッグ時は `-DHASHMAP_SEED=12345` をコンパイルオプションに指定すると seed を固定できます。`hashmap_seed()` で使用中の seed を `uint64_t` として取得できます。独自 `Hash` を指定した場合、そのハッシュ関数の乱択方法は利用者が管理します。

## その他の実装

通常は `FastHashMap<Key,T,Hash>` を使用します。比較・調整用途として、同じ操作を持つ `FastHashMapDistance<Key,T,Hash>`、`FastHashMapCompact<Key,T,Hash>` と、基底の `FastDirectHashMap<Key,T,Hash=HashMapDefaultHash<Key>,Distance=true,Load=50,Compact=false,Group=false>` も利用できます。`Distance` は探索距離を保持するか、`Compact` は距離を 1 バイトに圧縮するか、`Group` は `Distance=false` かつ SSE2 対応環境でまとめて探索するかを指定します。`Load` は動的に確保した表の最大使用率の百分率（1〜99）です。`FastHashMap` は fingerprint 方式、使用率 50% です。

## 計算量・依存関係

衝突が集中すると検索・削除は最悪 $O(M)$、新しいバケット数を $M'$ とすると、全要素の再配置は最悪 $O(M+M'+n^2)$ になります。挿入の期待償却定数時間は通常の倍増による拡張を前提とし、明示的な `reserve` は別途計上します。全走査は $O(M)$ であり、削除後も容量を保持するため要素数だけには比例しません。保持領域は $O(M)$、再構築時は旧配列と新配列の両方を一時的に保持します。型自身が確保する領域は別途必要です。

標準ライブラリのみで動作します（SSE2 対応環境では再配置と任意の SIMD 探索で SSE2 を使用）。GNU C++17 以降を使用してください。`contains` も C++17 から使用できます。標準コンテナと同等の例外安全性・参照安定性は提供しません。
