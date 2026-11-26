# DS2026 算法与数据结构课程实验

使用 C++11 完成四个应用。每个实验一个独立 `main.cpp`，运行后演示样例并处理自定义输入。
所有核心数据结构与算法均使用自编 `mystl/` 库实现，标准库仅用于字符串、文件读写、计时与测试核对。

## 编译器与构建

- 编译器：g++（MinGW-w64 / TDM-GCC，支持 C++11 及以上即可）
- 代码未使用 C++17 独有特性，`-std=c++11` / `-std=c++14` / `-std=c++17` 均可编译。
  - 新版 g++（≥5）：直接用 `-std=c++17`。
  - 旧版 TDM-GCC 4.9.2（Dev-C++ 5.11 自带）：用 `-std=c++11` 或 `-std=c++14`。

### 构建命令（在 DS2026 根目录执行）

```bash
# 实验一：表达式计算器
g++ -std=c++17 -O2 exp/exp1/main.cpp -I mystl -o exp1.exe

# 实验二：Huffman 文本编解码
g++ -std=c++17 -O2 exp/exp2/main.cpp -I mystl -o exp2.exe

# 实验三：校园导航
g++ -std=c++17 -O2 exp/exp3/main.cpp -I mystl -o exp3.exe

# 实验四：百万条记录排序
g++ -std=c++17 -O2 exp/exp4/main.cpp -I mystl -o exp4.exe

# 注：若编译器提示不认识 -std=c++17，把上面四处的 -std=c++17 换成 -std=c++11 即可。
```

## 运行命令

从 **DS2026 仓库根目录**运行（数据路径在代码中写为 `exp/expN/data/...`）。

| 实验 | 运行命令 | 说明 |
|------|----------|------|
| exp1 | `./exp1.exe` | 逐行读 `exp/exp1/data/expressions.txt` 输出结果或错误 |
| exp2 | `./exp2.exe` | 默认读 training_letters.txt 统计频数，再读 stdin 待编码文本；`./exp2.exe tiny` 演示 aaabbc（9位）；`./exp2.exe avalon` 用演讲频数编码 Dream! |
| exp3 | `./exp3.exe` | 交互查询：`bfs` / `distance` / `close` / `open`；`./exp3.exe <地图文件>` 可指定地图（如 `exp/exp3/data/campus_map_unreachable.txt` 验证不可达） |
| exp4 | `./exp4.exe` | 8 条试例（含统计）+ 九份基准 + 直接插入对比 + 百万统计 |

### exp3 交互命令示例

```
bfs 01 08                  # 最少路段查询
distance 01 08             # 最短距离查询
distance 01 08 02          # 经停 02 明德南楼
close 09 30                # 封闭道路
open 09 30                 # 恢复道路
quit                       # 退出
```

## 目录结构

```
DS2026/
|-- README.md
|-- mystl_test.cpp          mystl 自编库验证入口
|-- mystl/                 自编数据结构库
|   |-- vector.h           向量（动态数组）
|   |-- list.h             列表（双向链表）
|   |-- stack.h            栈
|   |-- queue.h            队列（环形数组）
|   |-- bitmap.h           位图（位串）
|   |-- binary_tree.h      二叉树
|   |-- bst.h              二叉搜索树 BST
|   |-- avl.h              AVL 平衡二叉搜索树
|   |-- hash_table.h       散列表（哈希表，链地址法）
|   |-- priority_queue.h   优先级队列（完全二叉堆）
|   |-- leftist_heap.h     优先级队列（左式堆）
|   +-- graph.h            图（邻接矩阵）
+-- exp/
    |-- exp1/  main.cpp    data/expressions.txt
    |-- exp2/  main.cpp    data/{training_letters,tiny_aaabbc,avalon_frequencies}.txt
    |-- exp3/  main.cpp    data/{campus_map,campus_map_unreachable}.txt, campus_routes.png
    +-- exp4/  main.cpp sort.h   data/{readings_demo.txt, benchmark/, external/}
```

## mystl 已实现结构（验证入口）

四个实验实际调用的结构：

| 结构 | 文件 | 使用实验 |
|------|------|----------|
| 向量 Vector | `vector.h` | exp4（排序容器）、exp3（dist/prev 数组） |
| 栈 Stack | `stack.h` | exp1（操作数栈 + 运算符栈） |
| 队列 Queue | `queue.h` | exp3（BFS） |
| 位图 Bitmap | `bitmap.h` | exp2（编码位串） |
| 二叉树 BinaryTree | `binary_tree.h` | exp2（Huffman 树） |
| 完全二叉堆优先队列 PriorityQueue | `priority_queue.h` | exp2（Huffman 建树） |
| 图 Graph（邻接矩阵） | `graph.h` | exp3（建图 + BFS/Dijkstra） |

按课程章节补齐的其余结构（均有独立功能验证）：

| 结构 | 文件 | 说明 |
|------|------|------|
| 列表 List | `list.h` | 双向链表，头尾插入/删除、查找 |
| 二叉搜索树 BST | `bst.h` | 插入/删除/查找/最值 |
| AVL 树 | `avl.h` | 旋转维持平衡，插入/删除/查找 |
| 散列表 HashTable | `hash_table.h` | 链地址法，字符串键的增删查改 |
| 左式堆 LeftistHeap | `leftist_heap.h` | 可合并最小堆，push/pop/merge |

### 验证入口

`mystl_test.cpp` 对上述全部结构做功能测试（插入/删除/查找/遍历/堆序/图边权等）：

```bash
g++ -std=c++11 -O2 mystl_test.cpp -I mystl -o mystl_test.exe
./mystl_test.exe   # 输出 "全部结构验证通过"
```

## 数据来源

示例数据来自课程下发的 `DS2026_学生示例数据.zip`，解压后 `exp/` 已合并到本仓库，
各实验数据位于 `exp/expN/data/`。大规模基准与外排数据保留在本地，不上传 Git。
