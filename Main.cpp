/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:30:47
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;

void Print(int Bc[], int BlockCount)
{
    for (int I = 0; I < BlockCount; I++)
    {
        cout << Bc[I] << " ";
    }
    cout << endl;
}

int Travel(int Bc[], int BlockCount, int X)
{
    int Index = -1;
    int I;
    for (I = 0; I < BlockCount; I++)
    {
        if (Bc[I] == X)
        {
            Index = I;
            break;
        }
    }
    return Index;
}

void NRU(int Pc[], int Bc[], int PageCount, int BlockCount)
{
    cout << "Clock置换算法" << endl;
    if (PageCount <= BlockCount)
    {
        cout << "缺页次数为" << 0 << endl;
        cout << "缺页率为" << 0 << endl;
    }
    else
    {
        int NoPage = 0;
        int I, J;
        int* Bc1 = new int[BlockCount];
        for (I = 0; I < BlockCount; I++)  // 访问位初始化
        {
            Bc1[I] = 0;
        }
        int Replace = 0;
        for (I = 0; I < PageCount; I++)
        {
            cout << "引用页：" << Pc[I] << endl;
            int Index = Travel(Bc, BlockCount, Pc[I]);
            if (Index == -1)  // 页面不在内存
            {
                for (J = 0; J < BlockCount; J++)  // 查找访问位为0的页面
                {
                    if (Bc1[Replace] == 1)
                    {
                        Bc1[Replace] = 0;
                        Replace = (Replace + 1) % BlockCount;
                    }
                    else
                    {
                        break;
                    }
                }
                Bc[Replace] = Pc[I];
                Bc1[Replace] = 1;
                Replace = (Replace + 1) % BlockCount;
                NoPage++;
                cout << "物理块情况：";
                Print(Bc, BlockCount);
                cout << "标志位情况：";
                Print(Bc1, BlockCount);
            }
            else
            {
                Bc1[Index] = 1;
                Replace = (Index + 1) % BlockCount;
                cout << "物理块情况：";
                Print(Bc, BlockCount);
                cout << "标志位情况：";
                Print(Bc1, BlockCount);
            }
            cout << endl;
        }
        cout << "缺页次数为:" << NoPage << endl;
        cout << "缺页率为:" << (float)NoPage / PageCount << endl;
        delete Bc1;
    }
}

int main()
{
    int PageCount, BlockCount, I;
    cout << "输入页面数" << endl;
    cin >> PageCount;
    int* Pc = new int[PageCount];
    cout << "输入页面走向" << endl;
    for (I = 0; I < PageCount; I++)
    {
        cin >> Pc[I];
    }
    cout << "输入物理块数" << endl;
    cin >> BlockCount;

    int* Bc = new int[BlockCount];

    for (I = 0; I < BlockCount; I++)
    {
        Bc[I] = -1;
    }
    NRU(Pc, Bc, PageCount, BlockCount);

    delete Bc;
    delete Pc;
    return 0;
}