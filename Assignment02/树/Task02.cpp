#include <iostream>
#include <fstream>
#include <string>
using namespace std;

typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct HTNode {
    int weight, parent, lchild, rchild;
    unsigned char data;
};
typedef HTNode HuffmanTree[512];  // 下标从 1 开始，最多 256 个叶子

// 1. 在没有双亲的结点中选出权值最小的两个
void Select(HuffmanTree HT, int n, int &s1, int &s2) {
    s1 = s2 = 0;
    for (int i = 1; i <= n; i++) {
        if (HT[i].parent) continue;
        if (!s1 || HT[i].weight < HT[s1].weight) {
            s2 = s1;
            s1 = i;
        } else if (!s2 || HT[i].weight < HT[s2].weight)
            s2 = i;
    }
}

int CreateHuffmanTree(HuffmanTree HT, const string &text) {
    int freq[256] = {}, n = 0;
    for (unsigned char c : text) freq[c]++;
    for (int i = 0; i < 256; i++) {
        if (freq[i]) {
            HT[++n].data = i;
            HT[n].weight = freq[i];
        }
    }
    for (int i = n+1; i <= 2*n-1; i++) {
        int s1, s2;
        Select(HT, i-1, s1, s2);
        HT[s1].parent = HT[s2].parent = i;
        HT[i].lchild = s1;
        HT[i].rchild = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
    return n;
}

// 2. 从叶子向根回溯，左边为 0，右边为 1
Status Encode(HuffmanTree HT, int n, const string &text) {
    string code[256];
    ofstream table("code.txt"), fout("encoded.txt");
    for (int i = 1; i <= n; i++) {
        string s;
        int j = i;
        while (HT[j].parent) {
            int p = HT[j].parent;
            s = (HT[p].lchild == j ? '0' : '1') + s;
            j = p;
        }
        if (n == 1) s = "0";
        code[HT[i].data] = s;
        table << (int)HT[i].data << ' ' << s << '\n';
    }
    for (unsigned char c : text) fout << code[c];
    table.close();
    fout.close();
    return table && fout;
}

// 3. 重新读取编码文件，每到叶子就输出字符并回到根
Status Decode(HuffmanTree HT, int n) {
    ifstream fin("encoded.txt");
    ofstream fout("decoded.txt", ios::binary);
    int root = 2*n-1, p = root;
    char bit;
    while (fin.get(bit)) {
        if (bit != '0' && bit != '1') return ERROR;
        if (n > 1) p = bit == '0' ? HT[p].lchild : HT[p].rchild;
        else if (bit != '0') return ERROR;
        if (p <= n) {
            fout.put(HT[p].data);
            p = root;
        }
    }
    fout.close();
    return fin.eof() && p == root && fout;
}

int main(int argc, char *argv[]) {
    ifstream fin(argc > 1 ? argv[1] : "2.2.txt", ios::binary);
    string text((istreambuf_iterator<char>(fin)), {});
    if (text.empty()) {
        cerr << "Cannot read input or empty file." << endl;
        return 1;
    }
    HuffmanTree HT = {};
    int n = CreateHuffmanTree(HT, text);
    if (!Encode(HT, n, text) || !Decode(HT, n)) {
        cerr << "Encoding or decoding failed." << endl;
        return 1;
    }
    // 4. 按字节比较，保留原文中的空格、换行和标点
    ifstream check("decoded.txt", ios::binary);
    string result((istreambuf_iterator<char>(check)), {});
    cout << "Bytes = " << text.size() << ", symbols = " << n << endl;
    cout << (text == result ? "PASS" : "FAIL") << endl;
    return text == result ? 0 : 1;
}
