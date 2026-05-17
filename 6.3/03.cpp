#include <gtest/gtest.h>

#define MAXV 10
typedef struct {
    int numVertices, numEdges;
    char VerticesList[MAXV];
    int Edge[MAXV][MAXV];
} MGraph;

void DFS(MGraph G, int v, int &count, int visited[]) {
    visited[v] = 1;
    count++;
    for (int i = 0; i < G.numVertices; i++) {
        if (G.Edge[v][i] && !visited[i]) {
            DFS(G, i, count, visited);
        }
    }
}

bool isTree(MGraph G) {
    int visited[MAXV] = {0};
    int count = 0;

    DFS(G, 0, count, visited);

    return count == G.numVertices && G.numEdges == G.numVertices - 1;
}

TEST(Test, 1) {
    MGraph G = {5,
                4,
                {'A', 'B', 'C', 'D', 'E'},
                {{0, 1, 0, 0, 0},
                 {1, 0, 1, 1, 0},
                 {0, 1, 0, 0, 0},
                 {0, 1, 0, 0, 1},
                 {0, 0, 0, 1, 0}}};
    EXPECT_TRUE(isTree(G));
}

TEST(Test, 2) {
    MGraph G = {1, 0, {'A'}, {{0}}};
    EXPECT_TRUE(isTree(G));
}

TEST(Test, 3) {
    MGraph G = {4,
                4,
                {'A', 'B', 'C', 'D'},
                {{0, 1, 0, 1}, {1, 0, 1, 0}, {0, 1, 0, 1}, {1, 0, 1, 0}}};
    EXPECT_FALSE(isTree(G));
}

TEST(Test, 4) {
    MGraph G = {5,
                4,
                {'A', 'B', 'C', 'D', 'E'},
                {{0, 1, 0, 0, 0},
                 {1, 0, 0, 0, 0},
                 {0, 0, 0, 1, 1},
                 {0, 0, 1, 0, 0},
                 {0, 0, 1, 0, 0}}};
    EXPECT_FALSE(isTree(G));
}

TEST(Test, 5) {
    MGraph G = {4,
                2,
                {'A', 'B', 'C', 'D'},
                {{0, 1, 0, 0}, {1, 0, 1, 0}, {0, 1, 0, 1}, {0, 0, 1, 0}}};
    EXPECT_FALSE(isTree(G));
}
