#include <gtest/gtest.h>
#include <queue>

using namespace std;

#define MAXV 100
typedef struct {
    int numVertices, numEdges;
    char VerticesList[MAXV];
    int Edge[MAXV][MAXV];
} MGraph;

int uniquely(MGraph G) {
    int indegree[MAXV] = {0};
    for (int j = 0; j < G.numVertices; j++) {
        for (int i = 0; i < G.numVertices; i++) {
            indegree[j] += G.Edge[i][j];
        }
    }

    queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int i = q.front();
        q.pop();
        for (int j = 0; j < G.numVertices; j++) {
            if (G.Edge[i][j] == 1) {
                if (indegree[j] > 1) {
                    return 0;
                }
                if (indegree[j] == 1) {
                    indegree[j]--;
                    q.push(j);
                    break;
                }
            }
        }
    }
    return 1;
}

TEST(Test, UniquelyLinearGraph) {
    // Test case: linear graph 0->1->2, should have unique topological sort
    MGraph g;
    g.numVertices = 3;
    g.numEdges = 2;
    memset(g.Edge, 0, sizeof(g.Edge));
    g.Edge[0][1] = 1;
    g.Edge[1][2] = 1;
    EXPECT_EQ(1, uniquely(g));
}

TEST(Test, MultipleTopologicalSorts) {
    // Test case: diamond graph, has multiple topological sorts
    // 0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3
    // Can be sorted as [0,1,2,3] or [0,2,1,3]
    MGraph g;
    g.numVertices = 4;
    g.numEdges = 4;
    memset(g.Edge, 0, sizeof(g.Edge));
    g.Edge[0][1] = 1;
    g.Edge[0][2] = 1;
    g.Edge[1][3] = 1;
    g.Edge[2][3] = 1;
    EXPECT_EQ(0, uniquely(g));
}

TEST(Test, SimpleChain) {
    // Test case: simple chain 0->1
    MGraph g;
    g.numVertices = 2;
    g.numEdges = 1;
    memset(g.Edge, 0, sizeof(g.Edge));
    g.Edge[0][1] = 1;
    EXPECT_EQ(1, uniquely(g));
}

TEST(Test, SingleVertex) {
    // Test case: single vertex with no edges
    MGraph g;
    g.numVertices = 1;
    g.numEdges = 0;
    memset(g.Edge, 0, sizeof(g.Edge));
    EXPECT_EQ(1, uniquely(g));
}