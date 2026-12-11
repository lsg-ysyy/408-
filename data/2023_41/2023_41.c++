// 2023 年第 41 题
// 题型：综合应用题    分值：13 分
// 知识点：[23]
// 来源：https://www.408os.cn/exercise?year=2023&questionId=699

// ========================================================================
// 【题目】
// ========================================================================
// 已知有向图 G 采用邻接矩阵存储，类型定义如下：
//
// ---------- 题目给出的代码 ----------
// typedef struct {                    // 图的类型定义
//     int numVertices, numEdges;      // 图中顶点数和有向边数
//     char VerticesList[MAXV];        // 顶点表，MAXV 为已定义常量
//     int Edge[MAXV][MAXV];           // 邻接矩阵
// } MGraph;
//
// 。例如在题 41 图中，顶点 a 和 b 都是 K 顶点。
//
// 设计算法 int printVertices(MGraph G) 对给定任意非空有向图 G，输出 G 中所有 K 顶点的算法，并返回 K 顶点的个数。
//
// (1) 给出算法的设计思想。
//
// (2) 根据算法思想，写出 C/C++ 描述，并注释。

// ========================================================================
// 【图的类型定义】
// ========================================================================

#include <stdio.h>
#include <string.h>

#define MAXV 100

typedef struct
{                              // 图的类型定义
    int numVertices, numEdges; // 图中顶点数和有向边数
    char VerticesList[MAXV];   // 顶点表
    int Edge[MAXV][MAXV];      // 邻接矩阵，Edge[i][j] == 1 表示有边 i -> j
} MGraph;

// ========================================================================
// 【图的初始化】
// ========================================================================

// 按顶点名查找下标，找不到返回 -1
static int LocateVex(MGraph G, char v)
{
    for (int i = 0; i < G.numVertices; i++)
        if (G.VerticesList[i] == v)
            return i;
    return -1;
}

// 添加一条有向边 v -> w（自动去重）
static void AddEdge(MGraph *G, char v, char w)
{
    int i = LocateVex(*G, v);
    int j = LocateVex(*G, w);
    if (i < 0 || j < 0)
        return;
    if (G->Edge[i][j] == 0)
    {
        G->Edge[i][j] = 1;
        G->numEdges++;
    }
}

// 初始化一个示例有向图（5 个顶点，8 条边）
//
// 边集：a->b, a->c, a->d, b->d, b->e, c->e, d->a, e->a
//
// 各顶点出入度：
//   a: 出 3，入 2   -> K 顶点
//   b: 出 2，入 1   -> K 顶点
//   c: 出 1，入 1
//   d: 出 1，入 2
//   e: 出 1，入 2
// 预期 printVertices 输出 a、b，返回 2。
void InitGraph(MGraph *G)
{
    const char *names = "abcde";

    G->numVertices = 5;
    G->numEdges = 0;
    memset(G->Edge, 0, sizeof(G->Edge)); // 邻接矩阵清零

    for (int i = 0; i < G->numVertices; i++) // 填写顶点表
        G->VerticesList[i] = names[i];

    AddEdge(G, 'a', 'b');
    AddEdge(G, 'a', 'c');
    AddEdge(G, 'a', 'd');
    AddEdge(G, 'b', 'd');
    AddEdge(G, 'b', 'e');
    AddEdge(G, 'c', 'e');
    AddEdge(G, 'd', 'a');
    AddEdge(G, 'e', 'a');
}

// 打印邻接矩阵及每个顶点的出度、入度（便于对照检查算法结果）
void PrintGraph(MGraph G)
{
    printf("顶点数: %d，边数: %d\n\n", G.numVertices, G.numEdges);

    printf("邻接矩阵:\n    ");
    for (int i = 0; i < G.numVertices; i++)
        printf("%c ", G.VerticesList[i]);
    printf("\n");

    for (int i = 0; i < G.numVertices; i++)
    {
        printf("%c   ", G.VerticesList[i]);
        for (int j = 0; j < G.numVertices; j++)
            printf("%d ", G.Edge[i][j]);
        printf("\n");
    }

    printf("\n顶点  出度  入度\n");
    for (int i = 0; i < G.numVertices; i++)
    {
        int outDeg = 0, inDeg = 0;
        for (int j = 0; j < G.numVertices; j++)
        {
            outDeg += G.Edge[i][j]; // 第 i 行之和 = 出度
            inDeg += G.Edge[j][i];  // 第 i 列之和 = 入度
        }
        printf("  %c    %d     %d\n", G.VerticesList[i], outDeg, inDeg);
    }
    printf("\n");
}

// ========================================================================
// 【作答区】
// ========================================================================

// printVertices 由你单独实现（见上方声明）。
// int printVertices(MGraph G)
// {
//     int n = G.numVertices, sum = 0;
//     for (int k = 0; k < n; k++)
//     {
//         int n1 = 0, n2 = 0;
//         for (int j = 0; j < n; j++)
//         {
//             n1 += G.Edge[k][j]; // 统计出度
//         }
//         for (int i = 0; i < n; i++)
//         {
//             n2 += G.Edge[i][k]; // 统计入度
//         }
//         if (n1 > n2)
//         {
//             sum++;
//             printf("%c\n", G.VerticesList[k]);
//         }
//     }
//     return sum;
// }

// 优化
int printVertices(MGraph G)
{
    int n = G.numVertices, sum = 0;
    for (int k = 0; k < n; k++)
    {
        int n1 = 0, n2 = 0;
        for (int i = 0; i < n; i++)
        {
            n1 += G.Edge[k][i]; // 统计出度
            n2 += G.Edge[i][k]; // 统计入度
        }
        if (n1 > n2)
        {
            sum++;
            printf("%c\n", G.VerticesList[k]);
        }
    }
    return sum;
}


// ========================================================================
// 【测试程序】
// ========================================================================

int main(void)
{
    MGraph G;

    InitGraph(&G); // 初始化有向图
    PrintGraph(G); // 打印图的信息，方便核对

    int count = printVertices(G);
    printf("K 顶点个数: %d\n", count);

    return 0;
}
