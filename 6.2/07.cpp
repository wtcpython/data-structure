#include <gtest/gtest.h>

#define MAXV 10
typedef struct {
    int numVertices, numEdges;
    char VerticesList[MAXV];
    int Edge[MAXV][MAXV];
} MGraph;

int isExistEL(MGraph G) {
    int num = 0;
    int count = 0;
    for (int i = 0; i < G.numVertices; i++) {
        num = 0;
        for (int j = 0; j < G.numVertices; j++) {
            if (G.Edge[i][j] == 1) {
                num++;
            }
        }
        if (num % 2 != 0) {
            count++;
        }
    }
    if (count == 0 || count == 2) {
        return 1;
    }
    return 0;
}

TEST(Test, 1) {
    MGraph G{};
    G.numVertices = 4;
    G.numEdges = 4;

    G.Edge[0][1] = G.Edge[1][0] = 1;
    G.Edge[1][2] = G.Edge[2][1] = 1;
    G.Edge[2][3] = G.Edge[3][2] = 1;
    G.Edge[3][0] = G.Edge[0][3] = 1;

    EXPECT_EQ(isExistEL(G), 1);
}

TEST(Test, 2) {
    MGraph G{};
    G.numVertices = 4;
    G.numEdges = 3;

    G.Edge[0][1] = G.Edge[1][0] = 1;
    G.Edge[1][2] = G.Edge[2][1] = 1;
    G.Edge[2][3] = G.Edge[3][2] = 1;

    EXPECT_EQ(isExistEL(G), 1);
}

TEST(Test, 3) {
    MGraph G{};
    G.numVertices = 5;
    G.numEdges = 4;

    G.Edge[0][1] = G.Edge[1][0] = 1;
    G.Edge[0][2] = G.Edge[2][0] = 1;
    G.Edge[0][3] = G.Edge[3][0] = 1;
    G.Edge[0][4] = G.Edge[4][0] = 1;

    EXPECT_EQ(isExistEL(G), 0);
}