#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

struct TreeNode {
    string lastName, firstName, zodiacSign;
    int birthDate[3];
    TreeNode* left, * right;
};

// --- Прототипи ---
TreeNode* Insert(TreeNode* root, string ln, string fn, string sz, int d, int m, int y);
void SearchSign(TreeNode* root, string sign, bool& found);
void SaveTree(TreeNode* root, ofstream& out);
void DeleteTree(TreeNode*& root);
void DisplayAll(TreeNode* root);

int main() {
    TreeNode* root = nullptr;
    int choice;
    string filename, sign;

    do {
        cout << "\n--- ZODIAC TREE MENU ---\n";
        cout << "1. Add Person (BST by Last Name)\n2. Display All (Alphabetical)\n";
        cout << "3. Search by Zodiac Sign\n4. Save to File\n0. Exit\n>> ";
        cin >> choice;

        if (choice == 1) {
            string ln, fn, sz; int d, m, y;
            cout << "Last Name: "; cin >> ln; cout << "First Name: "; cin >> fn;
            cout << "Sign: "; cin >> sz; cout << "Birth Date (D M Y): "; cin >> d >> m >> y;
            root = Insert(root, ln, fn, sz, d, m, y);
        }
        else if (choice == 2) {
            DisplayAll(root);
        }
        else if (choice == 3) {
            cout << "Enter sign: "; cin >> sign;
            bool found = false;
            SearchSign(root, sign, found);
            if (!found) cout << "Not found.\n";
        }
    } while (choice != 0);

    DeleteTree(root);
    return 0;
}

// --- Реалізація ---
TreeNode* Insert(TreeNode* root, string ln, string fn, string sz, int d, int m, int y) {
    if (!root) return new TreeNode{ ln, fn, sz, {d, m, y}, nullptr, nullptr };
    if (ln < root->lastName) root->left = Insert(root->left, ln, fn, sz, d, m, y);
    else root->right = Insert(root->right, ln, fn, sz, d, m, y);
    return root;
}

void SearchSign(TreeNode* root, string sign, bool& found) {
    if (!root) return;
    SearchSign(root->left, sign, found);
    if (root->zodiacSign == sign) {
        cout << root->lastName << " " << root->firstName << endl;
        found = true;
    }
    SearchSign(root->right, sign, found);
}

void DisplayAll(TreeNode* root) {
    if (root) {
        DisplayAll(root->left);
        cout << root->lastName << " " << root->firstName << " - " << root->zodiacSign << endl;
        DisplayAll(root->right);
    }
}

void DeleteTree(TreeNode*& root) {
    if (root) {
        DeleteTree(root->left); DeleteTree(root->right);
        delete root; root = nullptr;
    }
}