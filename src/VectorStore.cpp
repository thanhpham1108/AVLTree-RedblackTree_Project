// NOTE: Per assignment rules, only this single include is allowed here.
#include "VectorStore.h"

// =====================================
// Helper functions
// =====================================

template<class K, class T>
void AVLTree<K,T>::clearHelper(AVLNode* root){
    if(root == nullptr) {
        return;
    } // stop neu root da la nullptr
    clearHelper(root->pLeft);
    clearHelper(root->pRight);
    delete root;


}

void printNSpace(int n) {
    for (int i = 0; i < n; i++) {
        cout << " ";
    }
}

template <class K, class T>
int AVLTree<K,T>::getSizeHelper(AVLNode* root) const {
    if(root == nullptr){
        return 0;
    }
    return 1 + getSizeHelper(root->pLeft) + getSizeHelper(root->pRight);

}
template <class K, class T>
int AVLTree<K,T>::getHeightHelper(AVLNode* root) const {
    if(root == nullptr){
        return 0;
    }
    int leftHeight = getHeightHelper(root->pLeft);
    int rightHeight = getHeightHelper(root->pRight);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

template <class K, class T>
void AVLTree<K, T>::inorderHelper(AVLNode* node, void (*action)(const T&)) const {
    if (node == nullptr) return;

    // Duyet trai'
    inorderHelper(node->pLeft, action);

    // cout data
    action(node->data);

    //duyet phai
    inorderHelper(node->pRight, action);
}




template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::leftBalance(AVLNode*& node, bool& taller){
    AVLNode* leftTree = node->pLeft;
    // If left tree is LL
    if(leftTree->balance == LH){
        node->balance = EH;
        leftTree-> balance = EH;
        node = rotateRight(node); 
        // Quay phai tai nut father 1 lan duy nhat
        taller = false;


     } else { 
        // LR -> rotate Left tai chil child sau do rotateRight tai grand parent
        AVLNode* rightTree = leftTree->pRight;
        // update balance before rotating
        if(rightTree->balance == LH){
            node->balance =  RH;
            leftTree->balance = EH;
        } else if(rightTree->balance == EH) {
            node->balance = EH;
            leftTree->balance = EH;

        } else {
            // rightTree->balance == RH
            node->balance = EH;
            leftTree->balance =   LH;

        }

        rightTree->balance = EH;
        node->pLeft = rotateLeft(leftTree);
        node = rotateRight(node);
        taller = false ;

     }
     return node;

}

template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::rightBalance(AVLNode*& node, bool& taller){
    AVLNode* rightTree = node->pRight;
    // case 1 RightRight
    if(rightTree->balance == RH){
        // update balance 
        node->balance = EH;
        rightTree->balance = EH;
        node = rotateLeft(node);
        taller = false;

    }
    // Truong hop 2 Right Left, phai xoay Right o node child cuoi' va xoay left at grandparent
    else {
        AVLNode* leftTree = rightTree->pLeft;
        if (leftTree->balance == RH) {
            node->balance = LH;
            rightTree->balance = EH;
        } else if (leftTree->balance == EH) {
            node->balance = EH;
            rightTree->balance = EH;
        } else { 
            // leftTree->balance == LH
            node->balance = EH;
            rightTree->balance = RH;
        }
        leftTree->balance = EH;
        node->pRight = rotateRight(rightTree);
        node = rotateLeft(node);
        taller = false;

    }

    return node;

}


template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::insertRec(AVLNode*& node, const K& key, const T& value, bool& taller) {
    // Base case node dang rong~
    if (node == nullptr) {
        taller = true; // Đánh dấu cây cao lên
        return new AVLNode(key, value);
    }

    if (key < node->key) {
        // key < node-> key hien tai thi insert trai'
        node->pLeft = insertRec(node->pLeft, key, value, taller);
        
        // rebalance right subtree
        if (taller) {
            if (node->balance == LH) {
                // dang lech ma con them Left higher thi goi leftBalance
                node = leftBalance(node, taller); 
            } 
            else if (node->balance == EH) {
                // dang can bang 
                node->balance = LH; 
            } 
            else { 
                // node->balance == RH
                // Đang lệch phải mà thêm trái -> Cân bằng lại, cây không cao lên nữa
                node->balance = EH; 
                taller = false;     
            }
        }
    }
    else if (key > node->key) {
        // Chèn sang phải
        node->pRight = insertRec(node->pRight, key, value, taller);
        
        //  Quay lui và xử lý cân bằng bên PHẢI
        if (taller) {
            if (node->balance == LH) {
                // Đang lệch trái mà thêm phải -> Cân bằng lại
                node->balance = EH; 
                taller = false;
            } 
            else if (node->balance == EH) {
                // Đang cân bằng -> Giờ lệch phải
                node->balance = RH; 
            } 
            else { // node->balance == RH
                // Đang lệch phải mà thêm phải -> Mất cân bằng -> Gọi rightBalance
                node = rightBalance(node, taller); 
            }
        }
    }
    else {
        // Key trùng: Không làm gì cả, tắt cờ taller
        taller = false;
    }
    
    return node;
}

template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::removeRec(AVLNode*& node, const K& key, bool& shorter) {
    if (node == nullptr) {
        shorter = false;
        return nullptr;
    }

    if (key < node->key) {
        // Xóa bên trái
        node->pLeft = removeRec(node->pLeft, key, shorter);
        
        // Cân bằng khi bên trái ngắn đi (tương đương bên phải cao lên)
        if (shorter) {
            if (node->balance == LH) {
                node->balance = EH;
                shorter = true;
            } else if (node->balance == EH) {
                node->balance = RH;
                shorter = false;
            } else { // RH - Bên phải đang cao hơn, giờ bên trái lại ngắn đi -> Mất cân bằng phải
                if (node->pRight->balance == LH) {
                    // Right-Left -> Xoay kép
                    AVLNode* rightTree = node->pRight;
                    AVLNode* leftTree = rightTree->pLeft;
                    
                    if (leftTree->balance == RH) {
                        rightTree->balance = EH; node->balance = LH;
                    } else if (leftTree->balance == EH) {
                        rightTree->balance = EH; node->balance = EH;
                    } else {
                        rightTree->balance = RH; node->balance = EH;
                    }
                    leftTree->balance = EH;
                    
                    node->pRight = rotateRight(rightTree);
                    node = rotateLeft(node);
                    shorter = true;
                } else { 
                    // Right-Right
                    if (node->pRight->balance == RH) {
                        node->balance = EH; node->pRight->balance = EH;
                        node = rotateLeft(node);
                        shorter = true;
                    } else { // Case EH (khi xóa mới gặp)
                        node->balance = RH; node->pRight->balance = LH;
                        node = rotateLeft(node);
                        shorter = false;
                    }
                }
            }
        }
    } 
    else if (key > node->key) {
        // Xóa bên phải (Logic đối xứng với bên trên)
        node->pRight = removeRec(node->pRight, key, shorter);
        
        if (shorter) {
            if (node->balance == RH) {
                node->balance = EH; shorter = true;
            } else if (node->balance == EH) {
                node->balance = LH; shorter = false;
            } else { // LH - Mất cân bằng trái
                if (node->pLeft->balance == RH) {
                    // Left-Right -> Xoay kép
                    AVLNode* leftTree = node->pLeft;
                    AVLNode* rightTree = leftTree->pRight;
                    
                    if (rightTree->balance == LH) {
                        leftTree->balance = EH; node->balance = RH;
                    } else if (rightTree->balance == EH) {
                        leftTree->balance = EH; node->balance = EH;
                    } else {
                        leftTree->balance = LH; node->balance = EH;
                    }
                    rightTree->balance = EH;
                    
                    node->pLeft = rotateLeft(leftTree);
                    node = rotateRight(node);
                    shorter = true;
                } else {
                    // Left-Left
                    if (node->pLeft->balance == LH) {
                        node->balance = EH; node->pLeft->balance = EH;
                        node = rotateRight(node);
                        shorter = true;
                    } else {
                        node->balance = LH; node->pLeft->balance = RH;
                        node = rotateRight(node);
                        shorter = false;
                    }
                }
            }
        }
    } 
    else {
        // Tìm thấy node cần xóa
        AVLNode* deleteNode = node;
        
        if (node->pLeft == nullptr) {
            AVLNode* newRoot = node->pRight;
            delete deleteNode;
            shorter = true;
            return newRoot;
        } 
        else if (node->pRight == nullptr) {
            AVLNode* newRoot = node->pLeft;
            delete deleteNode;
            shorter = true;
            return newRoot;
        } 
        else {
            // Có 2 con: Tìm successor (nhỏ nhất bên phải)
            AVLNode* successor = node->pRight;
            while (successor->pLeft != nullptr) {
                successor = successor->pLeft;
            }
            
            // Copy dữ liệu
            node->key = successor->key;
            node->data = successor->data;
            
            // Đệ quy xóa successor ở nhánh phải
            node->pRight = removeRec(node->pRight, successor->key, shorter);
            
            // Copy lại logic cân bằng khi xóa bên phải (giống đoạn else if key > node->key ở trên)
            if (shorter) {
                 if (node->balance == RH) {
                    node->balance = EH; shorter = true;
                } else if (node->balance == EH) {
                    node->balance = LH; shorter = false;
                } else { // LH
                    if (node->pLeft->balance == RH) {
                        AVLNode* leftTree = node->pLeft;
                        AVLNode* rightTree = leftTree->pRight;
                        if (rightTree->balance == LH) {
                            leftTree->balance = EH; node->balance = RH;
                        } else if (rightTree->balance == EH) {
                            leftTree->balance = EH; node->balance = EH;
                        } else {
                            leftTree->balance = LH; node->balance = EH;
                        }
                        rightTree->balance = EH;
                        node->pLeft = rotateLeft(leftTree);
                        node = rotateRight(node);
                        shorter = true;
                    } else {
                        if (node->pLeft->balance == LH) {
                            node->balance = EH; node->pLeft->balance = EH;
                            node = rotateRight(node);
                            shorter = true;
                        } else {
                            node->balance = LH; node->pLeft->balance = RH;
                            node = rotateRight(node);
                            shorter = false;
                        }
                    }
                }
            }
        }
    }
    return node;
}



// =====================================
// AVLTree<K, T> implementation
// =====================================

template <class K, class T>
void AVLTree<K, T>::printTreeStructure() const {
    int height = this->getHeight();
		if (this->root == NULL)
		{
			cout << "NULL\n";
			return;
		}
		queue<AVLNode *> q;
		q.push(root);
		AVLNode *temp;
		int count = 0;
		int maxNode = 1;
		int level = 0;
		int space = pow(2, height);
		printNSpace(space / 2);
		while (!q.empty())
		{
			temp = q.front();
			q.pop();
			if (temp == NULL)
			{
				cout << " ";
				q.push(NULL);
				q.push(NULL);
			}
			else
			{
				cout << temp->data;
				q.push(temp->pLeft);
				q.push(temp->pRight);
			}
			printNSpace(space);
			count++;
			if (count == maxNode)
			{
				cout << endl;
				count = 0;
				maxNode *= 2;
				level++;
				space /= 2;
				printNSpace(space / 2);
			}
			if (level == height)
				return;
		}
}

template <class K, class T>
AVLTree<K,T>::AVLTree(){
    root = nullptr;

}

template <class K, class T>
AVLTree<K,T>::~AVLTree(){
    clear();
}

template <class K, class T>
void AVLTree<K,T>::clear() {

    clearHelper(root);
    root = nullptr;

}




template <class K, class T>
bool AVLTree<K,T>::empty() const {
    return root==nullptr;

}

template <class K, class T>
int AVLTree<K,T>::getHeight() const {
    return getHeightHelper(root);
}



template <class K, class T>
int AVLTree<K,T>::getSize() const{
    return getSizeHelper(root);



}


template<class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::rotateRight(AVLNode*& node){
if(node == nullptr || node->pLeft == nullptr){
    return node;
}
AVLNode* tempRoot = node->pLeft;
AVLNode* childtempNode = tempRoot->pRight;
tempRoot->pRight = node;
node->pLeft = childtempNode;

return tempRoot;


}


template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::rotateLeft(AVLNode*& node){
    if(node == nullptr || node->pRight == nullptr){
        return node;
    }
    AVLNode* tempRoot = node->pRight;
    AVLNode* childtempRoot = tempRoot->pLeft;
    tempRoot->pLeft = node;
    node->pRight = childtempRoot;

    return tempRoot;

}


template <class K, class T>
bool AVLTree<K,T>::contains(const K& key) const {
    if(root == nullptr) return 0;
    AVLNode* temp = root;
    while(temp){
        if(temp->key == key ) return 1;
        if(key < temp->key ){
             temp = temp->pLeft;
        } else {
            temp = temp->pRight;
        }

    }

    return 0;

}


template <class K, class T>
void AVLTree<K, T>::insert(const K& key, const T& value) {
    bool taller = false;
    this->root = insertRec(this->root, key, value, taller);
}



template <class K, class T>
void AVLTree<K, T>::remove(const K& key) {
    bool shorter = false;
    this->root = removeRec(this->root, key, shorter);
}





// Hàm public
template <class K, class T>
void AVLTree<K, T>::inorderTraversal(void (*action)(const T&)) const {
    inorderHelper(this->root, action);
}


//TODO: Implement all AVLTree<K, T> methods here
// Helper function to print n spaces for tree visualization


// =====================================
// RedBlackTree<K, T> implementation
// =====================================

template <class K, class T>
void RedBlackTree<K, T>::printTreeStructure() const {
    if (this->root == nullptr) {
        cout << "NULL\n";
        return;
    }
    
    queue<RBTNode*> q;
    q.push(root);
    RBTNode* temp;
    int count = 0;
    int maxNode = 1;
    int level = 0;
    
    // Calculate tree height for spacing
    int height = 0;
    queue<RBTNode*> heightQ;
    heightQ.push(root);
    while (!heightQ.empty()) {
        int size = heightQ.size();
        height++;
        for (int i = 0; i < size; i++) {
            RBTNode* node = heightQ.front();
            heightQ.pop();
            if (node->left) heightQ.push(node->left);
            if (node->right) heightQ.push(node->right);
        }
    }
    
    int space = pow(2, height);
    printNSpace(space / 2);
    
    while (!q.empty()) {
        temp = q.front();
        q.pop();
        
        if (temp == nullptr) {
            cout << "NULL";
            q.push(nullptr);
            q.push(nullptr);
        } else {
            // Print node data and color as tuple: (data, color)
            cout << "(" << temp->data << ",";
            if (temp->color == RED) {
                cout << "R)";
            } else {
                cout << "B)";
            }
            
            q.push(temp->left);
            q.push(temp->right);
        }
        
        printNSpace(space);
        count++;
        
        if (count == maxNode) {
            cout << endl;
            count = 0;
            maxNode *= 2;
            level++;
            space /= 2;
            printNSpace(space / 2);
        }
        
        if (level == height) {
            return;
        }
    }
}



//TODO: Implement all other RedBlackTree<K, T> methods here


template <class K, class T>
RedBlackTree<K, T>::RedBlackTree(){  
    root = nullptr;

}

template <class K,class T>
void RedBlackTree<K,T>::clearHelper(RBTNode*& node)  {
    if(node == nullptr){
        return;
    }
    
    
    clearHelper(node->left);
    clearHelper(node->right);
    delete node; 
}

template <class K, class T>
int RedBlackTree<K,T>::sizeHelper(RBTNode* node) const{
    if (node == nullptr){
        return 0;
    }
     return 1 + sizeHelper(node->left) +sizeHelper(node->right);
}

template<class K, class T>
RedBlackTree<K,T>::~RedBlackTree(){

    clear();
}

template <class K, class T>
void RedBlackTree<K,T>::clear() {
    clearHelper(root);
    root = nullptr;
}

template <class K, class T>
bool RedBlackTree<K,T>::empty() const {
    return root == nullptr;
}

template <class K,class T>
int RedBlackTree<K,T>::size() const {
return sizeHelper(root);
}

template <class K, class T>
void RedBlackTree<K, T>::rotateLeft(RBTNode* node) {
    RBTNode* rightChild = node->right;
    node->right = rightChild->left;

    if (node->right != nullptr)
        node->right->parent = node;

    rightChild->parent = node->parent;

    if (node->parent == nullptr)
        root = rightChild;
    else if (node == node->parent->left)
        node->parent->left = rightChild;
    else
        node->parent->right = rightChild;

    rightChild->left = node;
    node->parent = rightChild;
}

// ============================================================
// Helper: Xoay Phải (Right Rotate) - Đối xứng
// ============================================================
template <class K, class T>
void RedBlackTree<K, T>::rotateRight(RBTNode* node) {
    RBTNode* leftChild = node->left;
    node->left = leftChild->right;

    if (node->left != nullptr)
        node->left->parent = node;

    leftChild->parent = node->parent;

    if (node->parent == nullptr)
        root = leftChild;
    else if (node == node->parent->right)
        node->parent->right = leftChild;
    else
        node->parent->left = leftChild;

    leftChild->right = node;
    node->parent = leftChild;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::find(const K& key) const {
    RBTNode* temp = root;
    while (temp){
        if(key < temp->key ){
            temp = temp->left;

        } else if (key > temp->key){
            temp = temp->right;
        } else {
            return temp;
        }
    }
    return nullptr;

}

template <class K, class T>
bool RedBlackTree<K,T>::contains(const K& key) const {
return find(key) != nullptr; // neu no tim duoc node no se tra ve type RBTNode*, 
// khong tim duoc se tra ve nullptr nen minh cho != nullptr


}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K, T>::lowerBoundNode(const K& key) const {
    RBTNode* temp = root;
    RBTNode* result = nullptr; // khoi tao nullptr truoc
    while(temp ){
        if(temp->key >= key){
//Thoa dieu kien
            result = temp;
            // luu ket qa moi nhat sau do tip tuc tim kiem neu no temp->key >= key moi' ma no be hon

            temp = temp->left;


        } else {
            temp = temp->right;

        }

    }
    return result;

}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::upperBoundNode(const K& key) const {
    RBTNode* temp = root;
    RBTNode* result = nullptr;

    while (temp != nullptr) {
        if (temp->key > key) { 
            // 1. Thỏa mãn điều kiện (> key) - Khác biệt duy nhất nằm ở dấu so sánh này
            // Lưu lại làm ứng viên
            result = temp; 
            
            // 2. Tiếp tục tìm kiếm bên TRÁI để tìm số nhỏ hơn (gần với key hơn)
            temp = temp->left;
        } else {
            // 3. Không thỏa mãn (temp->key <= key)
            // Node này nhỏ hơn hoặc bằng, cần tìm số lớn hơn hẳn -> Sang PHẢI
            temp = temp->right;
        }
    }
    return result;
}


template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::lowerBound(const K& key, bool& found) const {
    RBTNode* temp = lowerBoundNode(key);
    if(temp ){ // tim dc thi tra ve
        found = 1;
        return temp;
    } 
    // Neu khong tim ra 
    found =false ;
    return nullptr;

}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::upperBound(const K& key, bool& found) const {
    RBTNode* node = upperBoundNode(key);
    if(node){ // tim duoc node do' thi tra ve
        found = 1;
        return node;
    } 

    // neu khong tim duoc
    found = 0;
    return nullptr;
}

template <class K, class T>
void RedBlackTree<K, T>::fixInsertion(RBTNode*& node) {
    RBTNode* parent = nullptr;
    RBTNode* grandparent = nullptr;
    RBTNode* ptr = node; // Dùng biến tạm để duyệt

    // Lặp chừng nào node không phải root, node là ĐỎ và cha cũng là ĐỎ
    while (ptr != root && ptr->color != BLACK && ptr->parent->color == RED) {
        parent = ptr->parent;
        grandparent = parent->parent;

        /* TRƯỜNG HỢP A: Cha là con TRÁI của Ông nội */
        if (parent == grandparent->left) {
            RBTNode* uncle = grandparent->right;

            /* Case 1: Chú là ĐỎ -> Chỉ cần đổi màu (Recolor) */
            if (uncle != nullptr && uncle->color == RED) {
                grandparent->color = RED;
                parent->color = BLACK;
                uncle->color = BLACK;
                ptr = grandparent; // Đẩy vấn đề lên ông nội để kiểm tra tiếp
            } 
            else {
                /* Case 2: Chú là ĐEN (hoặc null), và node là con PHẢI -> Xoay trái tại Cha */
                if (ptr == parent->right) {
                    rotateLeft(parent);
                    ptr = parent;
                    parent = ptr->parent;
                }

                /* Case 3: Chú là ĐEN, và node là con TRÁI -> Xoay phải tại Ông nội */
                rotateRight(grandparent);
                // Đổi màu sau khi xoay
                Color tempColor = parent->color;
                parent->color = grandparent->color;
                grandparent->color = tempColor;
                ptr = parent;
            }
        }
        /* TRƯỜNG HỢP B: Cha là con PHẢI của Ông nội (Đối xứng) */
        else {
            RBTNode* uncle = grandparent->left;

            /* Case 1: Chú là ĐỎ */
            if (uncle != nullptr && uncle->color == RED) {
                grandparent->color = RED;
                parent->color = BLACK;
                uncle->color = BLACK;
                ptr = grandparent;
            } 
            else {
                /* Case 2: Chú là ĐEN, node là con TRÁI -> Xoay phải tại Cha */
                if (ptr == parent->left) {
                    rotateRight(parent);
                    ptr = parent;
                    parent = ptr->parent;
                }

                /* Case 3: Chú là ĐEN, node là con PHẢI -> Xoay trái tại Ông nội */
                rotateLeft(grandparent);
                // Đổi màu
                Color tempColor = parent->color;
                parent->color = grandparent->color;
                grandparent->color = tempColor;
                ptr = parent;
            }
        }
    }
    // Luôn đảm bảo gốc là màu ĐEN
    root->color = BLACK;
}

template <class K, class T>
void RedBlackTree<K, T>::insert(const K& key, const T& value) {
    // 1. BST Insert thông thường
    RBTNode* newNode = new RBTNode(key, value); // Constructor đã gán RED
    
    if (root == nullptr) {
        newNode->color = BLACK;
        root = newNode;
        return;
    }

    RBTNode* temp = root;
    RBTNode* parent = nullptr;
    
    while (temp != nullptr) {
        parent = temp;
        if (key < temp->key)
            temp = temp->left;
        else if (key > temp->key)
            temp = temp->right;
        else {
            // Key đã tồn tại -> Không làm gì cả (theo đề bài)
            delete newNode; 
            return;
        }
    }

    // Gắn kết nối cha-con
    newNode->parent = parent;
    if (key < parent->key)
        parent->left = newNode;
    else
        parent->right = newNode;

    // 2. Sửa lỗi màu
    fixInsertion(newNode);
}



template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::timNode(const K& key) {
    RBTNode* temp = this->root;
    while (temp != nullptr) {
        if (key < temp->key) temp = temp->left;
        else if (key > temp->key) temp = temp->right;
        else return temp;
    }
    return nullptr;
}

// Helper: Transplant (Doi node u thay the boi v) - Chuan CLRS
template <class K, class T>
void RedBlackTree<K, T>::transplant(RBTNode* u, RBTNode* v) {
    if (u->parent == nullptr) {
        this->root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != nullptr) {
        v->parent = u->parent;
    }
}

// -----------------------------------------------------------------------
// HAM REMOVE VA FIXDELETE (Da chuyen comment sang tieng Viet khong dau)
// -----------------------------------------------------------------------

template <class K, class T>
void RedBlackTree<K, T>::remove(const K& key) {
    // 1. Tim node can xoa
    RBTNode* z = timNode(key);
    if (!z) return; // Khong tim thay

    RBTNode* y = z;           // y la node thuc su bi xoa hoac di chuyen
    RBTNode* x = nullptr;     // x la node con thay the vi tri cua y
    RBTNode* xParent = nullptr; // Luu cha cua x (quan trong khi x la nullptr)
    Color yOriginalColor = y->color;

    // CASE 1: z co it hon 2 con (Chi con phai hoac khong co con)
    if (!z->left) {
        x = z->right;
        xParent = z->parent; // Neu x null, xParent van tro dung cha cua z
        transplant(z, z->right);
    }
    // CASE 2: z chi co con trai
    else if (!z->right) {
        x = z->left;
        xParent = z->parent;
        transplant(z, z->left);
    }
    // CASE 3: z co du 2 con -> Dung Predecessor (Max Left)
    else {
        // Tim node lon nhat ben trai
        y = z->left;
        while (y->right) y = y->right;

        yOriginalColor = y->color;
        x = y->left; // Predecessor chi co the co con trai (hoac khong)

        if (y->parent == z) {
            // Truong hop dac biet: y la con truc tiep cua z
            xParent = y; 
        } else {
            // y nam sau ben duoi
            transplant(y, y->left);
            xParent = y->parent; // Luu cha cua x truoc khi y di chuyen
            
            y->left = z->left;
            y->left->parent = y;
        }

        // Thay the z bang y
        transplant(z, y);
        
        y->right = z->right;
        y->right->parent = y;
        y->color = z->color; // y nhan mau cua z de bao toan tinh chat den
    }

    delete z; // Giai phong bo nho node bi xoa

    // Neu node bi mat di (y) la mau DEN, cay bi mat can bang den -> Can fix
    if (yOriginalColor == BLACK) {
        fixDelete(x, xParent);
    }
}

template <class K, class T>
void RedBlackTree<K, T>::fixDelete(RBTNode* x, RBTNode* parent) {
    // Lambda helper: Lay mau an toan (nullptr coi la DEN)
    auto colorOf = [](RBTNode* n) {
        return n ? n->color : BLACK;
    };

    // Neu root null hoac (x null va khong co parent) thi khong can fix
    if (!root) return;

    // Lap chung nao x chua phai root va x mang mau DEN (Double Black)
    while (x != root && colorOf(x) == BLACK) {
        
        // Truong hop A: x la con TRAI
        if (x == (parent ? parent->left : nullptr)) {
            RBTNode* w = parent ? parent->right : nullptr; // Anh em cua x

            // Case 1: Anh em la DO
            if (colorOf(w) == RED) {
                w->color = BLACK;
                parent->color = RED;
                rotateLeft(parent); // Xoay de anh em moi la DEN
                w = parent ? parent->right : nullptr;
            }

            // Case 2: Anh em DEN va ca 2 con cua no deu DEN
            if (colorOf(w ? w->left : nullptr) == BLACK &&
                colorOf(w ? w->right : nullptr) == BLACK) {
                if (w) w->color = RED; // Day loi Double Black len cha
                x = parent;
                parent = x ? x->parent : nullptr;
            } else {
                // Case 3: Anh em DEN, con trai DO, con phai DEN
                if (colorOf(w ? w->right : nullptr) == BLACK) {
                    if (w && w->left) w->left->color = BLACK;
                    if (w) {
                        w->color = RED;
                        rotateRight(w);
                    }
                    w = parent ? parent->right : nullptr;
                }
                
                // Case 4: Anh em DEN, con phai DO
                if (w) w->color = parent ? parent->color : BLACK;
                if (parent) parent->color = BLACK;
                if (w && w->right) w->right->color = BLACK;
                rotateLeft(parent);
                x = root; // Ket thuc
                parent = nullptr;
            }
        }
        // Truong hop B: x la con PHAI (Doi xung)
        else {
            RBTNode* w = parent ? parent->left : nullptr; // Anh em

            // Case 1 (Mirror): Anh em DO
            if (colorOf(w) == RED) {
                w->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                w = parent ? parent->left : nullptr;
            }

            // Case 2 (Mirror): 2 con anh em DEN
            if (colorOf(w ? w->right : nullptr) == BLACK &&
                colorOf(w ? w->left : nullptr) == BLACK) {
                if (w) w->color = RED;
                x = parent;
                parent = x ? x->parent : nullptr;
            } else {
                // Case 3 (Mirror): Con trai DEN, con phai DO
                if (colorOf(w ? w->left : nullptr) == BLACK) {
                    if (w && w->right) w->right->color = BLACK;
                    if (w) {
                        w->color = RED;
                        rotateLeft(w);
                    }
                    w = parent ? parent->left : nullptr;
                }
                
                // Case 4 (Mirror): Con trai DO
                if (w) w->color = parent ? parent->color : BLACK;
                if (parent) parent->color = BLACK;
                if (w && w->left) w->left->color = BLACK;
                rotateRight(parent);
                x = root;
                parent = nullptr;
            }
        }
    }

    if (x) x->color = BLACK;
}


///


// Helper de tinh successor cho RBT, duyet tu lowerbound -> upperbound

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

static vector<VectorRecord*> tempList;

void collectToStaticList(const VectorRecord& rec) {
    // const_cast để bỏ const, giúp ta thao tác được với con trỏ sau này
    tempList.push_back(const_cast<VectorRecord*>(&rec));
}



static void (*_staticActionPtr)(vector<float>&, int, string&) = nullptr;

// Hàm cầu nối: Khớp với traverse của AVL, bên trong gọi action của người dùng
void forEachBridge(const VectorRecord& rec) {
    if (_staticActionPtr != nullptr) {
        // Vì action yêu cầu tham chiếu không const (vector<float>&), 
        // ta phải dùng const_cast để bỏ const của record.
        VectorRecord& nonConstRec = const_cast<VectorRecord&>(rec);
        
        // Gọi hàm action của user, truyền vào từng trường dữ liệu
        _staticActionPtr(*(nonConstRec.vector), nonConstRec.id, nonConstRec.rawText);
    }
}









/////////////////////////////////////////////////////////////////////////////





template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* treeSuccessor(typename RedBlackTree<K, T>::RBTNode* x) {
    if (x->right != nullptr) {
        x = x->right;
        while (x->left != nullptr) x = x->left;
        return x;
    }
    typename RedBlackTree<K, T>::RBTNode* y = x->parent;
    while (y != nullptr && x == y->right) {
        x = y;
        y = y->parent;
    }
    return y;
}


double VectorStore::cosineSimilarity(const vector<float>& v1, const vector<float>& v2){
    double dot =0.0;
    double normA = 0.0;
    double normB = 0.0;
    for(size_t i= 0 ; i < v1.size(); i++){
        dot += v1[i]*v2[i];
        normA += v1[i]*v1[i];
        normB += v2[i]*v2[i];

    }
    if(normA == 0 || normB == 0) return 0.0;
    return (dot)/(sqrt(normA) * sqrt(normB));

}
double VectorStore::l1Distance(const vector<float>& v1, const vector<float>& v2){
    double dist = 0.0;
    for(int i = 0 ; i < v1.size(); i++){
        dist += abs(v1[i] - v2[i]);

    }
    return dist;

}

double VectorStore::l2Distance(const vector<float>& v1, const vector<float>& v2){
double dist = 0.0;
for(int i = 0 ; i < v1.size() ; i++){
    double diff = abs(v1[i] - v2[i]);
    dist += diff*diff;

}
return sqrt(dist);


}

double VectorStore::distanceByMetric(const vector<float>& a, const vector<float>& b, const string& metric) const {
    if (metric == "cosine") {
        double dot = 0.0, normA = 0.0, normB = 0.0;
        for (size_t i = 0; i < a.size(); ++i) {
            dot += a[i] * b[i];
            normA += a[i] * a[i];
            normB += b[i] * b[i];
        }
        return (normA == 0 || normB == 0) ? 0.0 : dot / (sqrt(normA) * sqrt(normB));
    } else if (metric == "manhattan") {
        double dist = 0.0;
        for (size_t i = 0; i < a.size(); ++i) dist += abs(a[i] - b[i]);
        return dist;
    } else { // euclidean
        double dist = 0.0;
        for (size_t i = 0; i < a.size(); ++i) dist += (a[i] - b[i]) * (a[i] - b[i]);
        return sqrt(dist);
    }
}


// ============================================================
// VectorStore: Constructor & Basic Management
// ============================================================

VectorStore::VectorStore(int dimension,
                    vector<float>* (*embeddingFunction)(const string&),
                    const vector<float>& referenceVector) {
                        this->dimension = dimension;
                        this->embeddingFunction = embeddingFunction;
                        this->referenceVector = new vector<float>(referenceVector);

                        this->vectorStore = new AVLTree<double,VectorRecord>();
                        this->normIndex = new RedBlackTree<double, VectorRecord>();

                        this->rootVector  = nullptr;
                        this->count = 0;
                        this->averageDistance = 0.0;



                    }

VectorStore::~VectorStore(){
    clear();
    delete referenceVector;
    delete vectorStore;
    delete normIndex;

}

int VectorStore::size(){
    return count;

}

bool VectorStore::empty(){
    return count==0;

}

void VectorStore::clear(){
    // Lấy tất cả record ra để xóa dữ liệu vector<float>*
    if (count > 0) {
        tempList.clear();
        vectorStore->inorderTraversal(collectToStaticList);
        for (VectorRecord* rec : tempList) {
            // VectorRecord không có destructor xóa vector*, nên ta phải tự xóa
            if (rec->vector != nullptr) {
                delete rec->vector; 
                rec->vector = nullptr;
            }
        }
    }

    // Sau khi xóa dữ liệu raw, mới xóa cấu trúc cây
    vectorStore->clear();
    normIndex->clear();
    rootVector = nullptr;
    count = 0;
    averageDistance = 0.0;
}



void VectorStore::forEach(void (*action)(vector<float>&, int, string&)) {
    // 1. Lưu hàm của user vào biến tĩnh toàn cục
    _staticActionPtr = action;
    
    // 2. Duyệt cây bằng hàm cầu nối
    vectorStore->inorderTraversal(forEachBridge);
    
    // 3. Dọn dẹp (Reset biến tĩnh để an toàn)
    _staticActionPtr = nullptr;
}

////////////////////top// DAta procesing
// Thêm vào VectorStore.cpp

void VectorStore::setReferenceVector(const std::vector<float>& newReference) {
    delete this->referenceVector;
    this->referenceVector = new std::vector<float>(newReference);

    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    std::vector<VectorRecord*> allRecords = tempList;

    if (allRecords.empty()) {
        this->averageDistance = 0.0;
        return;
    }

    double totalDist = 0.0;
    for (VectorRecord* rec : allRecords) {
        double newDist = distanceByMetric(*(rec->vector), *referenceVector, "euclidean");
        rec->distanceFromReference = newDist; 
        totalDist += newDist;
    }
    this->averageDistance = totalDist / allRecords.size();

    // Tìm Root mới
    double minDiff = 1e9;
    VectorRecord* newRoot = nullptr;

    for (VectorRecord* rec : allRecords) {
        double diff = std::abs(rec->distanceFromReference - averageDistance);
        
        // Strict inequality (<) để ổn định
        if (diff < minDiff - 1e-9) {
            minDiff = diff;
            newRoot = rec;
        }
    }

    if (newRoot != nullptr) {
        rebuildTreeWithNewRoot(newRoot);
    }
}


vector<float>* VectorStore::preprocessing(string rawText ){
    vector<float>* vec = this->embeddingFunction(rawText);
    if((int)vec->size() > this->dimension ){
        vec->resize(this->dimension);

    } else if ((int)vec->size() < this->dimension) {
        vec->resize(this->dimension, 0.0f);
    }
    return vec;
    
}


// Helper to rebalance from sorted array
void buildBalancedAVL_FromValues(const vector<VectorRecord>& records, int start, int end, AVLTree<double, VectorRecord>* tree) {
    if (start > end) return;
    int mid = (start + end) / 2;
    tree->insert(records[mid].distanceFromReference, records[mid]);
    
    buildBalancedAVL_FromValues(records, start, mid - 1, tree);
    buildBalancedAVL_FromValues(records, mid + 1, end, tree);
}






vector<VectorRecord*> VectorStore::getAllVectorsSortedByDistance() const {

    tempList.clear();

    vectorStore->inorderTraversal(collectToStaticList);
    
    // Trả về bản sao của danh sách đã thu thập
    return tempList;
}



typename AVLTree<double, VectorRecord>::AVLNode* buildTreeRec(
    const vector<VectorRecord>& records, int start, int end, int& height) {
    
    if (start > end) {
        height = 0;
        return nullptr;
    }
    
    int mid = (start + end) / 2;
    
    // Tạo node mới từ dữ liệu bản sao
    auto node = new typename AVLTree<double, VectorRecord>::AVLNode(records[mid].distanceFromReference, records[mid]);
    
    int hLeft = 0;
    int hRight = 0;
    
    // Đệ quy xây dựng cây con trái và phải
    node->pLeft = buildTreeRec(records, start, mid - 1, hLeft);
    node->pRight = buildTreeRec(records, mid + 1, end, hRight);
    
    // Cập nhật chiều cao
    height = 1 + std::max(hLeft, hRight);
    
    // Cập nhật Balance Factor thủ công (quan trọng để các thao tác sau này đúng)
    int bal = hRight - hLeft;
    if (bal > 0) node->balance = RH;
    else if (bal < 0) node->balance = LH;
    else node->balance = EH;
    
    return node;
}

double myAbs(double x) {
    return (x < 0) ? -x : x;
}

// Hàm so sánh 2 VectorRecord (Distance tăng dần, nếu bằng thì ID tăng dần)
bool compareRecords(const VectorRecord& a, const VectorRecord& b) {
    // So sánh distance với sai số epsilon
    double diff = a.distanceFromReference - b.distanceFromReference;
    if (diff < -1e-9) return true;  // a < b (về distance)
    if (diff > 1e-9) return false;  // a > b (về distance)
    
    // Nếu distance bằng nhau, so sánh ID
    return a.id < b.id;
}

void mergeRecords(vector<VectorRecord>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Tạo mảng tạm
    vector<VectorRecord> L(n1);
    vector<VectorRecord> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        // Sử dụng hàm so sánh tùy chỉnh
        if (compareRecords(L[i], R[j])) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy phần còn lại
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Hàm Merge Sort chính cho VectorRecord
void mergeSortRecords(vector<VectorRecord>& arr, int left, int right) {
    if (left >= right) return;
    
    int mid = left + (right - left) / 2;
    mergeSortRecords(arr, left, mid);
    mergeSortRecords(arr, mid + 1, right);
    mergeRecords(arr, left, mid, right);
}


void VectorStore::rebuildTreeWithNewRoot(VectorRecord* newRoot) {
    // 1. Lưu ID
    int targetId = newRoot->id;

    // 2. Backup dữ liệu
    std::vector<VectorRecord> backupRecords;
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    for(VectorRecord* ptr : tempList) {
        backupRecords.push_back(*ptr); 
    }

    // 3. Xóa cây cũ
    vectorStore->clear();
    
    // 4. SORT LẠI (Dùng hàm Merge Sort thủ công vừa viết)
    if (!backupRecords.empty()) {
        mergeSortRecords(backupRecords, 0, (int)backupRecords.size() - 1);
    }

    // 5. Tìm vị trí Root mới
    int rootIndex = -1;
    for(size_t i = 0; i < backupRecords.size(); ++i) {
        if(backupRecords[i].id == targetId) {
            rootIndex = i;
            break;
        }
    }
    
    // Fallback
    if (rootIndex == -1) {
        if (!backupRecords.empty()) rootIndex = 0;
        else return;
    }

    // 6. Dựng cây thủ công (Manual Build)
    VectorRecord rootData = backupRecords[rootIndex];
    auto rootNode = new typename AVLTree<double, VectorRecord>::AVLNode(rootData.distanceFromReference, rootData);
    
    int hLeft = 0;
    int hRight = 0;
    
    rootNode->pLeft = buildTreeRec(backupRecords, 0, rootIndex - 1, hLeft);
    rootNode->pRight = buildTreeRec(backupRecords, rootIndex + 1, (int)backupRecords.size() - 1, hRight);
    
    // Tính balance
    int bal = hRight - hLeft;
    if (bal > 0) rootNode->balance = RH;
    else if (bal < 0) rootNode->balance = LH;
    else rootNode->balance = EH;

    // 7. Gán vào Store
    vectorStore->root = rootNode;
    this->rootVector = &(vectorStore->root->data);
}


void VectorStore::addText(string rawText) {
    vector<float>* vec = preprocessing(rawText);
    double dist = distanceByMetric(*vec, *referenceVector, "euclidean");
    
    // --- Tính ID ---
    int maxId = 0;
    if (this->count > 0) {
        tempList.clear();
        vectorStore->inorderTraversal(collectToStaticList);
        for (VectorRecord* rec : tempList) {
            if (rec->id > maxId) maxId = rec->id;
        }
    }
    int newId = maxId + 1; 

    // --- Tạo Record ---
    VectorRecord* record = new VectorRecord(newId, rawText, vec, dist);
    
    double normSq = 0.0;
    for (float v : *vec) normSq += v * v;
    record->norm = sqrt(normSq);
    normIndex->insert(record->norm, *record);
    
    double totalDist = this->averageDistance * this->count;
    this->averageDistance = (totalDist + dist) / (this->count + 1);
    this->count++;

    // Insert vào cây (có thể làm cây lệch tạm thời, nhưng rebuild sẽ sửa)
    vectorStore->insert(dist, *record);
    
    if (count == 1) {
        this->rootVector = &(vectorStore->getRoot()->data);
        return;
    }
    
    // --- Tìm ứng viên tốt nhất ---
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    
    VectorRecord* bestCandidate = nullptr;
    double minDiff = 1e9;
    
    for(VectorRecord* rec : tempList) {
        double diff = abs(rec->distanceFromReference - averageDistance);
        
        // CHÚ Ý: Dùng so sánh CHẶT (<) để giữ ổn định Root cũ khi bằng nhau (Fix Test 205)
        if (diff < minDiff - 1e-9) { 
            minDiff = diff;
            bestCandidate = rec;
        }
    }
    
    if (bestCandidate != nullptr && bestCandidate->id != rootVector->id) {
        rebuildTreeWithNewRoot(bestCandidate);
    }
}







//////////////////////////////// VectorStore  removal
bool VectorStore::removeAt(int index) {
    if (index < 0 || index >= count) throw std::out_of_range("Index is invalid!");
    
    // 1. Lấy danh sách để tìm mục tiêu
    // (Lưu ý: Hàm này trả về con trỏ trỏ thẳng vào trong Node của cây)
    std::vector<VectorRecord*> records = getAllVectorsSortedByDistance();
    VectorRecord* target = records[index];
    
    // ---------------------------------------------------------
    // BƯỚC QUAN TRỌNG: SAO LƯU DỮ LIỆU RA BIẾN CỤC BỘ
    // ---------------------------------------------------------
    double distRef = target->distanceFromReference; // Lưu key AVL
    double normVal = target->norm;                  // Lưu key RBT
    std::vector<float>* vecPtr = target->vector;    // Lưu con trỏ dữ liệu vector
    // ---------------------------------------------------------

    // 2. Cập nhật Average Distance
    double totalDist = averageDistance * count;
    totalDist -= distRef; // Dùng biến đã lưu
    count--;
    averageDistance = (count > 0) ? (totalDist / count) : 0.0;
    
    // Kiểm tra xem có phải đang xóa Root không
    bool deletingRoot = (target == rootVector);
    
    // 3. Xóa khỏi 2 cây (Dùng biến đã lưu)
    vectorStore->remove(distRef); // Node bị hủy, 'target' giờ là phế liệu
    normIndex->remove(normVal);   // An toàn vì dùng 'normVal' đã lưu
    
    // 4. Giải phóng bộ nhớ của vector dữ liệu
    if (vecPtr != nullptr) {
        delete vecPtr; // An toàn vì dùng 'vecPtr' đã lưu
    }
    
    // 5. Tái cấu trúc nếu xóa nhầm Root
    if (count > 0 && deletingRoot) {
        // Tìm vector mới gần average nhất
        VectorRecord* newRoot = findVectorNearestToDistance(averageDistance);
        if (newRoot) {
            rebuildTreeWithNewRoot(newRoot);
        }
    } else if (count == 0) {
        rootVector = nullptr;
    }
    
    return true;
}

//////////////////////////////////////////SEARHHHHHHH


double VectorStore::estimateD_Linear(const vector<float>& query, int k, double averageDistance, 
                                     const vector<float>& reference, double c0_bias, double c1_slope) {
    double d_r = distanceByMetric(query, reference, "euclidean");
    return abs(d_r - averageDistance) + c1_slope * averageDistance * k + c0_bias;
}

// 1. Hàm so sánh: Trả về true nếu a < b (dist nhỏ hơn -> id nhỏ hơn)
static bool compareDistIds(const pair<double, int>& a, const pair<double, int>& b) {
    const double EPS = 1e-9;
    if (abs(a.first - b.first) > EPS) {
        return a.first < b.first; // Ưu tiên distance nhỏ hơn
    }
    return a.second < b.second;   // Nếu distance bằng nhau, ưu tiên ID nhỏ hơn
}

// 2. Hàm trộn (Merge)
static void merge(vector<pair<double, int>>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Tạo mảng tạm
    vector<pair<double, int>> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        // Nếu L[i] <= R[j] (theo quy tắc compareDistIds)
        // !compareDistIds(R[j], L[i]) nghĩa là không phải (R < L) => L <= R
        if (!compareDistIds(R[j], L[i])) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    // Copy phần còn lại
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

// 3. Hàm đệ quy Merge Sort
static void mergeSort(vector<pair<double, int>>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}




int* VectorStore::topKNearest(const vector<float>& query, int k, string metric) {
    if (k <= 0 || k > count) throw length_error("Invalid k"); 
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan") throw invalid_argument("Invalid metric");

    // B1: Tính chuẩn query
    double queryNorm = 0.0;
    for (float v : query) queryNorm += v * v;
    queryNorm = sqrt(queryNorm);
    
    // B2: Ước lượng bán kính D
    double D = estimateD_Linear(query, k, averageDistance, *referenceVector);
    
    // B3: Lọc ứng viên bằng RBT
    double lowerVal = queryNorm - D;
    double upperVal = queryNorm + D;
    
    bool foundLow = false, foundHigh = false;
    auto lowNode = normIndex->lowerBound(lowerVal, foundLow);
    auto highNode = normIndex->upperBound(upperVal, foundHigh);
    
    // THÊM: Nếu không tìm thấy cận nào hợp lệ thì trả về rỗng (tránh crash)
    if (lowNode == nullptr && highNode == nullptr) {
         cout << "Value m: 0" << endl;
         return new int[0];
    }

    vector<VectorRecord*> candidates;
    
    // Duyệt từ lowNode đến highNode
    auto curr = lowNode;
    while (curr != nullptr && curr != highNode) {
        candidates.push_back(&(curr->data));
        curr = treeSuccessor<double, VectorRecord>(curr);
    }
    
    cout << "Value m: " << candidates.size() << endl;
    
    // B4: Tính khoảng cách thật
    vector<pair<double, int>> resultDistances;
    for (auto rec : candidates) {
        double dist = distanceByMetric(query, *(rec->vector), metric);
        
        // Với Cosine, distanceByMetric trả về độ tương đồng.
        // Cần đổi sang dạng "khoảng cách" (càng nhỏ càng tốt) để sort tăng dần.
        if (metric == "cosine") {
             dist = 1.0 - dist; // 1.0 - similarity
        }
        resultDistances.push_back({dist, rec->id});
    }
    
    // B5: Sort bằng MERGE SORT
    if (!resultDistances.empty()) {
        mergeSort(resultDistances, 0, (int)resultDistances.size() - 1);
    }
    
    // B6: Lấy top K kết quả đầu tiên
    int actualK = (int)resultDistances.size() < k ? (int)resultDistances.size() : k;
    
    int* resultIds = new int[actualK];
    for (int i = 0; i < actualK; i++) {
        resultIds[i] = resultDistances[i].second;
    }
    
    return resultIds;
}

/////////////////////////////////////////
////GETTER SETTER///////////////
VectorRecord* VectorStore::getVector(int index) {
    if (index < 0 || index >= count) throw out_of_range("Index is invalid!");
    
    // Cách sửa: Lấy hết ra list rồi truy cập index
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    
    return tempList[index];
}

string VectorStore::getRawText(int index) {
    return getVector(index)->rawText;
}

int VectorStore::getId(int index) {
    return getVector(index)->id;
}

vector<float>* VectorStore::getReferenceVector() const {
    return referenceVector;
}

VectorRecord* VectorStore::getRootVector() const {
    return rootVector;
}

double VectorStore::getAverageDistance() const {
    return averageDistance;
}

void VectorStore::setEmbeddingFunction(vector<float>* (*newFunc)(const string&)) {
    this->embeddingFunction = newFunc;
}

double VectorStore::getMaxDistance() const {
    if (count == 0) return -1.0;
    // Cách đơn giản: Lấy list sorted -> phần tử cuối cùng
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    if (!tempList.empty()) return tempList.back()->distanceFromReference;
    return 0.0;
}

double VectorStore::getMinDistance() const {
    if (count == 0) return -1.0;
    // Cách đơn giản: Lấy list sorted -> phần tử đầu tiên
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    if (!tempList.empty()) return tempList.front()->distanceFromReference;
    return 0.0;
}

VectorRecord VectorStore::computeCentroid(const std::vector<VectorRecord*>& records) const {
    VectorRecord centroid;
    
    // --- CẬP NHẬT THEO YÊU CẦU CỦA THẦY ---
    centroid.id = -1;
    centroid.rawText = "centroid";
    centroid.rawLength = 8; // Độ dài của chuỗi "centroid"
    // --------------------------------------

    if (records.empty()) return centroid;
    
    int dim = this->dimension;
    vector<float>* centerVec = new vector<float>(dim, 0.0f);
    
    for (const auto* rec : records) {
        for (int i = 0; i < dim; ++i) {
            (*centerVec)[i] += (*rec->vector)[i];
        }
    }
    
    for (int i = 0; i < dim; ++i) {
        (*centerVec)[i] /= records.size();
    }
    
    centroid.vector = centerVec;
    return centroid;
}



int VectorStore::findNearest(const vector<float>& query, string metric) {
    if (empty()) return -1;
    
    // Lấy danh sách ra
    vector<VectorRecord*> records = getAllVectorsSortedByDistance();
    
    int bestId = -1;
    double bestDist = (metric == "cosine") ? -2.0 : 1e9; 
    
    // Duyệt vòng lặp thường (NO LAMBDA)
    for (VectorRecord* rec : records) {
        double d = distanceByMetric(query, *(rec->vector), metric);
        bool isBetter = false;
        
        if (metric == "cosine") {
            if (d > bestDist) isBetter = true; 
        } else {
            if (d < bestDist) isBetter = true; 
        }
        
        if (isBetter) {
            bestDist = d;
            bestId = rec->id;
        }
    }
    return bestId;
}

VectorRecord* VectorStore::findVectorNearestToDistance(double targetDistance) const {
    if (count == 0) return nullptr;
    
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    
    VectorRecord* bestRec = nullptr;
    double minDiff = 1e9;
    
    for (VectorRecord* rec : tempList) {
        double diff = abs(rec->distanceFromReference - targetDistance);
        if (diff < minDiff) {
            minDiff = diff;
            bestRec = rec;
        }
    }
    return bestRec;
}

int* VectorStore::rangeQueryFromRoot(double minDist, double maxDist) const {
    vector<int> res;
    // Lấy toàn bộ danh sách (đã sort sẵn theo distance trong AVL)
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    
    for (VectorRecord* rec : tempList) {
        if (rec->distanceFromReference >= minDist && rec->distanceFromReference <= maxDist) {
            res.push_back(rec->id);
        }
    }
    
    int* arr = new int[res.size()];
    for(size_t i=0; i<res.size(); i++) arr[i] = res[i];
    return arr;
}

int* VectorStore::boundingBoxQuery(const vector<float>& minBound, const vector<float>& maxBound) const {
    vector<int> res;
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    
    for (VectorRecord* rec : tempList) {
        bool inside = true;
        // Kiểm tra từng chiều dữ liệu
        for (size_t i = 0; i < rec->vector->size(); ++i) {
            if ((*rec->vector)[i] < minBound[i] || (*rec->vector)[i] > maxBound[i]) {
                inside = false;
                break;
            }
        }
        if (inside) res.push_back(rec->id);
    }
    
    int* arr = new int[res.size()];
    for(size_t i=0; i<res.size(); i++) arr[i] = res[i];
    return arr;
}
int* VectorStore::rangeQuery(const vector<float>& query, double radius, string metric) const {
    // 1. Lấy danh sách vector ra
    tempList.clear();
    vectorStore->inorderTraversal(collectToStaticList);
    vector<VectorRecord*>& records = tempList;

    // 2. Lưu các cặp <Distance, ID> thỏa mãn điều kiện
    vector<pair<double, int>> validPairs;
    
    for (VectorRecord* rec : records) {
        // const_cast để gọi distanceByMetric
        double rawVal = const_cast<VectorStore*>(this)->distanceByMetric(query, *(rec->vector), metric);
        
        double finalDistance = rawVal;
        if (metric == "cosine") {
            finalDistance = 1.0 - rawVal; 
        }

        // Điều kiện: distance < radius (So sánh chặt)
        if (finalDistance < radius) {
            validPairs.push_back({finalDistance, rec->id});
        }
    }
    
    // 3. SORT kết quả (Yêu cầu mới)
    // Tăng dần theo Distance, nếu bằng thì theo ID nhỏ hơn
    // Tận dụng hàm mergeSort static đã viết ở trên
    if (!validPairs.empty()) {
        mergeSort(validPairs, 0, (int)validPairs.size() - 1);
    }
    
    // 4. Trích xuất ID ra mảng kết quả
    int* arr = new int[validPairs.size()];
    for(size_t i = 0; i < validPairs.size(); i++) {
        arr[i] = validPairs[i].second;
    }
    
    return arr;
}


// ============
// =====================================
// VectorRecord implementation
// =====================================



// Overload operator << for VectorRecord - prints only the id
std::ostream& operator<<(std::ostream& os, const VectorRecord& record) {
    os << record.id;
    return os;
}


// =====================================
// VectorStore implementation
// =====================================

//TODO: Implement all VectorStore methods here

// Explicit template instantiation for the type used by VectorStore
template class AVLTree<double, VectorRecord>;
template class AVLTree<double, double>;
template class AVLTree<int, double>;
template class AVLTree<int, int>;
template class AVLTree<double, string>;
template class AVLTree<int, string>;

template class RedBlackTree<double, VectorRecord>;
template class RedBlackTree<double, double>;
template class RedBlackTree<int, double>;
template class RedBlackTree<int, int>;
template class RedBlackTree<double, string>;
template class RedBlackTree<int, string>;



