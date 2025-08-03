#ifndef _BTREE_H
#define _BTREE_H

#include "vector.h"

namespace btree {
    template<typename T>
    class BTNode {
    public:
        BTNode() {
            parent = NULL;
            child.insert(0, NULL);
        }

        BTNode(T e, BTNode<T> *leftchild = NULL, BTNode<T> *rightchild = NULL) {
            parent = NULL;
            key.insert(0, e);
            child.insert(0, leftchild);
            child.insert(1, rightchild);
            if (leftchild) {
                leftchild->parent = this;
            }
            if (rightchild) {
                rightchild->parent = this;
            }
        }

        BTNode<T> *parent;//父节点
        vector<T> key;//关键码向量
        vector<BTNode<T> *> child;//孩子向量
    };

    template<typename T>
    class BTree {
    public:
        BTree(int order = 3) : _order(order), _size(0) {
            _root = new BTNode<T>();
        }

        ~BTree() {
            if (_root) {
                release(_root);
            }
        }

        int const order() {
            return _order;
        }

        int const size() {
            return _size;
        }

        BTNode<T> *&root() {
            return _root;
        }

        bool empty()const {
            return !_root;
        }

        BTNode<T> *search(const T &e) {//查找
            BTNode<T> *v = _root;//从根节点出发
            _hot = NULL;
            while (v) {//逐层查找
                int r = v->key.search(e);//在当前节点中，找到不大于e的最大关键码
                if (r >= 0 && (e == v->key[r])) {
                    return v;
                }
                _hot = v;
                v = v->child[r + 1];//失败 转入对应子树 _hot指向其父
            }

            return NULL;
        }

        bool insert(const T &e) {//插入
            BTNode<T> *v = search(e);
            if (v) {
                return false;
            }
            int r = _hot->key.search(e);
            _hot->key.insert(r + 1, e);
            _hot->child.insert(r + 2, NULL);
            _size++;
            solveOverFlow(_hot);
            return true;
        }

        bool remove(const T &e) {//删除
            BTNode<T> *v = search(e);
            if (v) {
                return false;
            }
            int r = _hot->key.search(e);
            if (v->child[0]) {
                BTNode<T> *u = v->child[r + 1];
                while (u->child[0]) {
                    u = u->child[0];
                }
                v->key[r] = u->key[0];
                v = u;
                r = 0;
            }
            v->key.remove(r);
            v->child.remove(r + 1);
            _size--; //初除e，以及其下两个外部节点之一
            solveUnderFlow(v); //如有必要，需做旋转或合并
            return true;
        }

        void inOrder() {
            inOrderTraversal(_root);
        }

    protected:
        int _size;//存放的关键码总数
        int _order;//B-树的阶次，至少为3——创建时指定，一般不能修改
        BTNode<T> *_root;
        BTNode<T> *_hot;//search()最后访问的非空（除非树空）的节点位置

        void inOrderTraversal(BTNode<T> *node) {
            if (node == nullptr) return;

            // 遍历所有键值和子节点
            for (int i = 0; i < node->key.size(); i++) {
                // 先访问第i个子节点
                inOrderTraversal(node->child[i]);
                // 然后访问第i个键值
                std::cout << node->key[i] << " ";
            }
            // 最后访问最后一个子节点
            inOrderTraversal(node->child[node->key.size()]);
        }

        void solveOverFlow(BTNode<T> *bnode) {//因插入而上溢之后的分裂处理
            if (_order >= bnode->child.size()) return;

            int s = _order / 2; //轴点（此时应有_order = key.size() = child.size() - 1）
            BTNode<T> *u = new BTNode<T>();//注意：新节点已有一个空孩子

            // 将bnode中s位置后的元素和子节点转移到新节点u
            for (int j = 0; j < _order - s - 1; j++) {
                // 转移子节点
                u->child.insert(j, bnode->child.remove(s + 1));
                // 转移键值
                u->key.insert(j, bnode->key.remove(s + 1));
            }

            // 转移最后一个子节点（比键值多一个）
            u->child[_order - s - 1] = bnode->child.remove(s + 1);

            // 如果转移的子节点不是叶子节点，更新它们的父指针
            if (u->child[0] != NULL) {
                for (int j = 0; j < _order - s; j++) {
                    u->child[j]->parent = u;
                }
            }

            // 获取当前节点的父节点
            BTNode<T> *p = bnode->parent;

            // 如果当前节点是根节点（没有父节点）
            if (!p) {
                // 创建新的根节点
                _root = p = new BTNode<T>();
                // 设置新根的第一个子节点为当前节点
                p->child[0] = bnode;
                bnode->parent = p;
            }

            // 在父节点中找到合适的插入位置
            // 使用bnode的第一个键值作为搜索键（可能不是最优选择）
            int r = 1 + p->key.search(bnode->key[0]);
            // 将bnode的中间键值提升到父节点
            p->key.insert(r, bnode->key.remove(s));
            // 将新节点u插入父节点的子节点列表
            p->child.insert(r + 1, u);
            u->parent = p;
            // 递归检查父节点是否因插入而上溢
            solveOverFlow(p);
        }

        void solveUnderFlow(BTNode<T> *bnode) {//因删除而下溢之后的合并处理
            if ((_order + 1) / 2 <= bnode->child.size()) {
                return;
            }
            BTNode<T> *p = bnode->parent;
            if (!p) { //递归基：已到根节点，没有孩子的下限
                if (!bnode->key.size() && bnode->child[0]) {
                    //但倘若作为树根的bnode已不含关键码，却有（唯一的）非空孩子，则
                    _root = bnode->child[0];
                    _root->parent = NULL; //返个节点可被跳过
                    bnode->child[0] = NULL;
                    release(bnode); //并销毁
                } //整树高度降低一局
                return;
            }

            //确定v是p的第r个孩子——此时bnode可能不含关键码，故不能通过关键码查找
            int r = 0;
            while (p->child[r] != bnode) r++;

            // 情况1：尝试向左兄弟借关键码
            if (0 < r) { //若bnode不是p的第一个孩子，则
                BTNode<T> *ls = p->child[r - 1]; //左兄弟必存在
                if ((_order + 1) / 2 < ls->child.size()) { // 左兄弟有富余
                    // 将父节点的关键码下移到当前节点
                    bnode->key.insert(0, p->key[r - 1]);
                    // 将左兄弟的最大关键码上移到父节点
                    p->key[r - 1] = ls->key.remove(ls->key.size() - 1);
                    // 将左兄弟的最右子节点转移给当前节点
                    bnode->child.insert(0, ls->child.remove(ls->child.size() - 1));
                    if (bnode->child[0]) bnode->child[0]->parent = bnode; // 更新父指针
                    return;
                }
            }
            // 情况2：尝试向右兄弟借关键码
            if (p->child.size() - 1 > r) { // 如果不是最后一个子节点
                BTNode<T> *rs = p->child[r + 1]; //右兄弟必存在
                if ((_order + 1) / 2 < rs->child.size()) { // 右兄弟有富余
                    // 将父节点的关键码下移到当前节点
                    bnode->key.insert(bnode->key.size(), p->key[r]);
                    // 将右兄弟的最小关键码上移到父节点
                    p->key[r] = rs->key.remove(0);
                    // 将右兄弟的最左子节点转移给当前节点
                    bnode->child.insert(bnode->child.size(), rs->child.remove(0));
                    if (bnode->child[bnode->child.size() - 1]) // 更新父指针
                        bnode->child[bnode->child.size() - 1]->parent = bnode;
                    return;
                }
            }

            // 情况3：左右兄弟都无法借出关键码，需要进行合并
            if (0 < r) { // 与左兄弟合并
                BTNode<T> *ls = p->child[r - 1]; //左兄弟必存在
                // 将父节点的关键码下移到左兄弟
                ls->key.insert(ls->key.size(), p->key.remove(r - 1));
                p->child.remove(r);// 从父节点移除当前节点

                // 转移当前节点的第一个子节点到左兄弟
                ls->child.insert(ls->child.size(), bnode->child.remove(0));
                if (ls->child[ls->child.size() - 1]) //bnode癿最左侧孩子过继给ls做最右侧孩子
                    ls->child[ls->child.size() - 1]->parent = ls;

                // 转移当前节点剩余的所有关键码和子节点到左兄弟
                while (!bnode->key.empty()) { //bnode剩余的关键码和孩子，依次转入ls
                    ls->key.insert(ls->key.size(), bnode->key.remove(0));
                    ls->child.insert(ls->child.size(), bnode->child.remove(0));
                    if (ls->child[ls->child.size() - 1]) ls->child[ls->child.size() - 1]->parent = ls;
                }
                release(bnode); //释放bnode
            }
            else { // 与右兄弟合并
                BTNode<T> *rs = p->child[r + 1];
                // 将父节点的关键码下移到右兄弟
                rs->key.insert(0, p->key.remove(r));
                p->child.remove(r);
                // 转移当前节点的最后一个子节点到右兄弟
                rs->child.insert(0, bnode->child.remove(bnode->child.size() - 1));
                if (rs->child[0]) rs->child[0]->parent = rs; //bnode的最左侧孩子过继给ls做最右侧孩子

                // 转移当前节点剩余的所有关键码和子节点到右兄弟
                while (!bnode->key.empty()) { //bnode剩余的关键码和孩子，依次转入rs
                    rs->key.insert(0, bnode->key.remove(bnode->key.size() - 1));
                    rs->child.insert(0, bnode->child.remove(bnode->child.size() - 1));
                    if (rs->child[0]) rs->child[0]->parent = rs;
                }
                release(bnode); //释放bnode
            }

            solveUnderFlow(p); // 递归检查父节点是否因合并而下溢，如有必要则继续分裂——至多递归O(logn)层
            return;
        }

        void release(BTNode<T> *node) {
            if (!node) return;  // 空指针检查

            // 递归释放所有子节点
            for (BTNode<T> *child : node->child) {
                release(child);  // 递归删除子节点
            }

            // 释放当前节点
            delete node;
        }
    };
}

#endif // !_BTREE_H
