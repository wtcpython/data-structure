#include <cstdio>
#include <gtest/gtest.h>

#define MAXV 10
typedef struct {
    int numVertices, numEdges;
    char VerticesList[MAXV];
    int Edge[MAXV][MAXV];
} MGraph;

int printVertices(MGraph G) {
    int count = 0;
    for (int i = 0; i < G.numVertices; i++) {
        int num = 0;
        for (int j = 0; j < G.numVertices; j++) {
            if (G.Edge[i][j] == 1) {
                num++;
            }
            if (G.Edge[j][i] == 1) {
                num--;
            }
        }
        if (num > 0) {
            count++;
            printf("%c ", G.VerticesList[i]);
        }
    }
    return count;
}

TEST(Test, 1) {
    MGraph G{};
    G.numVertices = 4;
    G.numEdges = 5;

    G.VerticesList[0] = 'A';
    G.VerticesList[1] = 'B';
    G.VerticesList[2] = 'C';
    G.VerticesList[3] = 'D';

    // A->B, A->D, B->D, B->C, C->D
    G.Edge[0][1] = 1;
    G.Edge[0][3] = 1;
    G.Edge[1][3] = 1;
    G.Edge[1][2] = 1;
    G.Edge[2][3] = 1;

    testing::internal::CaptureStdout();
    int count = printVertices(G);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(count, 2);
    EXPECT_EQ(output, "A B ");
}

TEST(Test, 2) {
    MGraph G{};
    G.numVertices = 3;
    G.numEdges = 3;

    G.VerticesList[0] = 'A';
    G.VerticesList[1] = 'B';
    G.VerticesList[2] = 'C';

    // A->B, B->C, C->A：每个顶点入度等于出度
    G.Edge[0][1] = 1;
    G.Edge[1][2] = 1;
    G.Edge[2][0] = 1;

    testing::internal::CaptureStdout();
    int count = printVertices(G);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(count, 0);
    EXPECT_EQ(output, "");
}

TEST(Test, 3) {
    MGraph G{};
    G.numVertices = 4;
    G.numEdges = 3;

    G.VerticesList[0] = 'A';
    G.VerticesList[1] = 'B';
    G.VerticesList[2] = 'C';
    G.VerticesList[3] = 'D';

    // A->B, A->C, B->A：只有顶点A满足出度-入度>0
    G.Edge[0][1] = 1;
    G.Edge[0][2] = 1;
    G.Edge[1][0] = 1;

    testing::internal::CaptureStdout();
    int count = printVertices(G);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(count, 1);
    EXPECT_EQ(output, "A ");
}