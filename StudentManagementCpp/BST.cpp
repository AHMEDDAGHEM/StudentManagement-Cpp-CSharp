#include "BST.h"

StudentBSTNode::StudentBSTNode(const Student& s)
    : data(s), left(nullptr), right(nullptr) {
}

StudentBST::StudentBST()
    : root(nullptr) {
}

// «·„œ„—: ÌÕ–› «·⁄‰«’— Ê«Õœ«  ·Ê «·¬Œ— Õ Ï  ›—€ «·‘Ã—…
StudentBST::~StudentBST() {
    while (root != nullptr) {
        remove(root->data.id);
    }
}

// «·≈÷«›…: «” Œœ«„ Õ·ﬁ…  ﬂ—«—Ì… ··Ê’Ê· ··„ﬂ«‰ «·„‰«”»
void StudentBST::insert(const Student& s) {
    if (root == nullptr) {
        root = new StudentBSTNode(s);
        return;
    }

    StudentBSTNode* current = root;
    while (true) {
        if (s.id < current->data.id) {
            // «·–Â«» ··Ì”«—
            if (current->left == nullptr) {
                current->left = new StudentBSTNode(s);
                break;
            }
            current = current->left;
        }
        else if (s.id > current->data.id) {
            // «·–Â«» ··Ì„Ì‰
            if (current->right == nullptr) {
                current->right = new StudentBSTNode(s);
                break;
            }
            current = current->right;
        }
        else {
            //  ÕœÌÀ «·»Ì«‰«  ≈–« ﬂ«‰ «·„⁄—› „ÊÃÊœ« „”»ﬁ«
            current->data = s;
            break;
        }
    }
}

// «·»ÕÀ: «” Œœ«„ Õ·ﬁ…  ﬂ—«—Ì… »œ·« „‰ «·«” œ⁄«¡ «·–« Ì
Student* StudentBST::search(int id) {
    StudentBSTNode* current = root;
    while (current != nullptr) {
        if (id == current->data.id) {
            return &current->data;
        }
        else if (id < current->data.id) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }
    return nullptr; // ·„ Ì „ «·⁄ÀÊ— ⁄·ÌÂ
}

// «·Õ–›: √’⁄» œ«·…°   ÿ·»   »⁄ «·√» (Parent) ÌœÊÌ«
void StudentBST::remove(int id) {
    if (root == nullptr) return;

    StudentBSTNode* parent = nullptr;
    StudentBSTNode* current = root;

    // 1. «·»ÕÀ ⁄‰ «·⁄ﬁœ… «·„—«œ Õ–›Â« „⁄ «·«Õ ›«Ÿ »«·√»
    while (current != nullptr && current->data.id != id) {
        parent = current;
        if (id < current->data.id)
            current = current->left;
        else
            current = current->right;
    }

    if (current == nullptr) return; // «·⁄‰’— €Ì— „ÊÃÊœ

    // «·¬‰ current Ìƒ‘— ··⁄ﬁœ… «·„—«œ Õ–›Â«

    // «·Õ«·… 3: ··⁄ﬁœ… ÿ›·«‰ (‰” »œ·Â« »√’€— ﬁÌ„… ›Ì «·Ì„Ì‰)
    if (current->left != nullptr && current->right != nullptr) {
        StudentBSTNode* successor = current->right;
        StudentBSTNode* successorParent = current;

        // «·»ÕÀ ⁄‰ «··«Õﬁ (√’€— ﬁÌ„… ›Ì «·‘Ã—… «·Ì„‰Ï)
        while (successor->left != nullptr) {
            successorParent = successor;
            successor = successor->left;
        }

        // ‰”Œ »Ì«‰«  «··«Õﬁ ≈·Ï «·⁄ﬁœ… «·Õ«·Ì…
        current->data = successor->data;

        //  ÕÊÌ· «·„‘ﬂ·… ·Õ–› ⁄ﬁœ… «··«Õﬁ («· Ì  „·ﬂ ÿ›·« Ê«Õœ« √Ê ·« ‘Ì¡)
        current = successor;
        parent = successorParent;
    }

    // «· ⁄«„· „⁄ «·Õ«·… 1 (·« √ÿ›«·) Ê«·Õ«·… 2 (ÿ›· Ê«Õœ)
    // ‰Õœœ «·ÿ›· «·„ÊÃÊœ (≈‰ ÊÃœ)
    StudentBSTNode* child;
    if (current->left != nullptr)
        child = current->left;
    else
        child = current->right;

    // —»ÿ «·√» »«·ÿ›· «·ÃœÌœ
    if (parent == nullptr) {
        // ‰Õ‰ ‰Õ–› «·Ã–—
        root = child;
    }
    else if (current == parent->left) {
        parent->left = child;
    }
    else {
        parent->right = child;
    }

    delete current;
}