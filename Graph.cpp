#include "CookHeader.h"

// Code09-02 개선된 무방향 그래프 G1
/*
typedef Array <Array <int>> Graph;
Graph initGraph(int size) {
    Graph G;
    Array <int> tmpAry;
    for (int i=0; i<size; i++) {
        tmpAry.clear();
        for (int k =0;k<size; k++)
            tmpAry.push_back(0);
        G.push_back(tmpAry);
    }
    return G;
}

Graph G1;
Array <string> nameAry = {"A","B","C","D","E","F"};
int A=0,B=1,C=2,D=3,E=4,F=5;

void printGraph(Graph g) {
    print("  ");
    for (int v =0; v < len(g); v++)
        print(nameAry[v] + "  ");
    println("");

    for (int row =0; row<len(g); row++) {
        print(nameAry[row]+" ");
        for (int col=0; col<len(g[row]); col++) {
            print(g[row][col]);
            print(" ");
        }
        println("");
    }
    println("");
}
int main() {
    int gSize = 6;
    G1 = initGraph(gSize);
    G1[A][B]=1;G1[A][C]=1;
    G1[B][A]=1;G1[B][D]=1;
    G1[C][A]=1;G1[C][D]=1;
    G1[D][B]=1;G1[D][C]=1;G1[D][E]=1;G1[D][F]=1;
    G1[E][D]=1;G1[E][F]=1;
    G1[F][D]=1;G1[F][E]=1;

    println("## G1 undirected Graph ##\n");
    printGraph(G1);
}
*/

// Code09_03 깊이 우선 탐색의 그래프 구현
/*
typedef Array <Array <int>> Graph;
Graph initGraph(int size) {
    Graph G;
    Array <int> tmpAry;
    for (int i = 0; i < size; i++) {
        tmpAry.clear();
        for (int k =0; k < size; k++)
            tmpAry.push_back(0);
        G.push_back(tmpAry);
    }
    return G;
}

Graph G1;
Array <int> stack;
Array <int> visitedAry;

int main() {
    Graph G1 = initGraph(4);
    G1[0][2] = 1; G1[0][3] = 1;
    G1[1][2] = 1;
    G1[2][0] = 1; G1[2][1] = 1; G1[2][3] = 1;
    G1[3][0] = 1; G1[3][2] = 1;

    println(" ## G1 undirected graph ## ");
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            print(G1[row][col]);
        }
        println("");
    }

    int current = 0; // 현재 정점을 가리키는 current 정점 A(0) 을 대입한다.
    stack.push_back(current); // 스택에 푸시한다.
    visitedAry.push_back(current); // 방문 기록에 추가

    while (len(stack) != 0) {
        // 현재 정점 A 에 연결된 다음 도착지점 A~D 열에서 1을 찾음
        int next = -1;
        for (int vertex = 0; vertex < 4; vertex++) {
            if (G1[current][vertex] == 1) {
                if (isInArray(visitedAry, vertex)) // 정점(vertex)가 방문기록(visitedAry)에 있는지
                { } // true 실행 ( 아무 동작 없음 )
                else { // false 방문 한 적이 없다면 실행
                    next = vertex; // 이전 정점에서 이동한 정점(next)을 다음 정점으로 설정 ( for 문 반복 )
                    break; // 설정 후 빠져나가기
                }
            }
        }
        if (next != -1) { // 다음에 방문 할 정점이 있는 경우
            current = next; // 위에서 지정한 next 정점을 현재로 지정 하고
            stack.push_back(current); // 스택에 푸시 ( 이정표 같은 느낌, 백트래킹을 하기 위함)
            visitedAry.push_back(current); // 방문 기록에 기록 ( 방문 스탬프 같은 느낌)
        }
        else { // 다음에 방문 할 정점이 없는 경우
            current = stack[len(stack) -1]; // 현재 방문한 정점에서 다음에 갈 정점(새로운 길) 이 없는 경우
            // 현재 방문 정점에서 -1 (백트래킹)
            stack.pop_back(); // 현재 정점으로 지정
        }
    }
    print("access routine --> ");
    for (int i =0; i < len(visitedAry); i++)
        print((char)('A'+visitedAry[i]));
}
*/

// Code09_05 최소 비용으로 자전거 도로를 건설하는 전체 코드

typedef Array <Array <int>> Graph;
Graph initGraph(int size) {
    Graph G;
    Array <int> tmpAry;
    for (int i = 0; i < size; i++) {
        tmpAry.clear();
        for (int k =0; k < size; k++)
            tmpAry.push_back(0);
        G.push_back(tmpAry);
    }
    return G;
}

Graph G1;
int gSize = 6;
Array <string> nameAry = {"Chuncheon", "Seoul","Sokcho","Daejeon","Gwangju","Busan"};
int Chuncheon = 0, Seoul = 1, Sokcho = 2, Daejeon = 3, Gwangju = 4, Busan = 5;

void printGraph(Graph g) {
    print(" ");
    for (int v = 0; v < len(g); v++)
        print(nameAry[v]+" ");
    println("");
    for (int row = 0; row < len(g); row++) {
        print(nameAry[row]+" ");
        for (int col =0; col < len(g[row]); col++) {
            if (g[row][col] == 0)
                print(" 0");
            else
                print(g[row][col]);
            print(" ");
        }
        println("");
    }
    println("");
}
bool findVertex(Graph g, int findVtx) {
    Array <int> stack;
    Array <int> visitedAry;

    int current = 0;
    stack.push_back(current);
    visitedAry.push_back(current);

    while (len(stack) != 0) {
        int next = -1;
        for (int vertex = 0; vertex < gSize; vertex++) {
            if (g[current][vertex] != 0) {
                if (isInArray(visitedAry, vertex))
                {}
                else {
                    next = vertex;
                    break;
                }
            }
        }
        if (next != -1) {
            current = next;
            stack.push_back(current);
            visitedAry.push_back(current);
        }
        else {
            current = stack[len(stack) -1];
            stack.pop_back();
        }
    }
    if (isInArray(visitedAry, findVtx))
        return true;
    else
        return false;
}

int main() {
    G1 = initGraph(gSize);
    G1[Chuncheon][Seoul] = 10; G1[Chuncheon][Sokcho] = 15;
    G1[Seoul][Chuncheon] = 10; G1[Seoul][Sokcho] = 40; G1[Seoul][Daejeon] = 11; G1[Seoul][Gwangju] = 50;
    G1[Sokcho][Chuncheon] = 15; G1[Sokcho][Seoul] = 40; G1[Sokcho][Daejeon] = 12;
    G1[Daejeon][Seoul] = 11; G1[Daejeon][Sokcho] = 10; G1[Daejeon][Gwangju] = 20; G1[Daejeon][Busan] = 30;
    G1[Gwangju][Seoul] = 50; G1[Gwangju][Daejeon] = 20; G1[Gwangju][Busan] = 25;
    G1[Busan][Daejeon] = 30; G1[Busan][Gwangju] = 25;

    println("## Overall Connectivity Map for Bicycle Path Construction ##\n");
    /*'전체 연결도'는 'Overall Connectivity Map' 또는 'Total Network Diagram'으로 표현할 수 있음
     * 자전거 도로 건설을 위한 전체 연결도
     */
    printGraph(G1);

    Array <Array <int>> edgeAry;
    for (int i =0; i < gSize; i++) {
        for (int k = 0; k < gSize; k++) {
            if (G1[i][k] != 0)
                edgeAry.push_back({G1[i][k], i, k});
        }
    }

    sortArray(edgeAry);
    reverseArray(edgeAry);

    Array <Array <int>> newAry;
    for (int i = 0; i < len(edgeAry); i += 2)
        newAry.push_back(edgeAry[i]);

    int index = 0;
    int start, end, saveCost;
    bool startYN, endYN;
    while (len(newAry) > gSize - 1) {
        start = newAry[index][1];
        end = newAry[index][2];
        saveCost = newAry[index][0];

        G1[start][end] = 0;
        G1[end][start] = 0;

        startYN = findVertex(G1, start);
        endYN = findVertex(G1, end);

        if (startYN && endYN)
            del(newAry, index);
        else {
            G1[start][end] = saveCost;
            G1[end][start] = saveCost;
            index++;
        }
    }
    println("## Minimum Cost Bicycle Path Network ##\n");
    /*보통 컴퓨터 과학이나 최적화 이론에서
     *'최소 신장 트리(Minimum Spanning Tree, MST)' 개념을 사용하여 **'Minimum Cost Network'**로 표현
     * 최소 비용의 자전거 도로 연결도
     */
    printGraph(G1);
}