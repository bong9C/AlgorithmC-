#define _CRT_SECURE_NO_WARNINGS

using namespace std;
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

#define Array vector

// --- 콘솔 출력 함수들 ---
inline void print(const string& s) {
    cout << s << " ";
}

template<typename T>
inline void print(const T& s) {
    cout << s << " ";
}

inline void println(const string& s) {
    cout << s << endl;
}

template<typename T>
inline void println(const T& s) {
    cout << s << endl;
}

// --- 배열 출력 ---
template<typename T>
inline void printArray(const vector<T>& ary) {
    cout << "[ ";
    for (auto& x : ary) cout << x << " ";
    cout << "]" << endl;
}

template<typename T>
inline void printArray_(const vector<T>& ary) {
    cout << "[ ";
    for (auto& x : ary) cout << x << " ";
    cout << "]";
}

template<typename T>
inline void printArray2(const vector<vector<T>>& ary2) {
    cout << "[ ";
    for (auto& r : ary2) {
        cout << "{ ";
        for (auto& x : r) cout << x << " ";
        cout << "} ";
    }
    cout << "]" << endl;
}

// --- 입력 ---
template<typename T>
inline void input(T& data, const string& msg) {
    cout << msg;
    cin >> data;
}

// --- 기타 편의 기능 ---
#define del(ary, position) ary.erase(ary.begin() + position)
#define len(ary) ((int)ary.size())

#define sortArray(ary) sort(ary.begin(), ary.end())
#define reverseArray(ary) reverse(ary.begin(), ary.end())
#define copyArray(source, target) target.assign(source.begin(), source.end())
#define insertArray(ary, position, data) ary.insert(ary.begin() + position, data)
#define isInArray(ary, data) (find(ary.begin(), ary.end(), data) != ary.end())
#define setArray(ary) ary.erase(unique(ary.begin(), ary.end()), ary.end())
#define removeChar(strr, chr) strr.erase(remove(strr.begin(), strr.end(), chr), strr.end())

Array<Array<int>> emptyArray2(int row, int col) {
    Array<Array<int>> ary2(row, Array<int>(col, 0));
    return ary2;
}
