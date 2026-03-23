#include "pch.h"
#include "CppUnitTest.h"
#include "../№3.12 (бінарне дерево)/Source.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ZodiacTreeTests
{
    TEST_CLASS(ZodiacTreeTests)
    {
    public:

        TEST_METHOD(TestBSTInsertionOrder)
        {
            // Arrange: Створюємо порожнє дерево
            TreeNode* root = nullptr;

            // Act: Додаємо три записи з різними прізвищами
            // Прізвища: "Ivanov", "Abramov", "Petrov"
            root = Insert(root, "Ivanov", "Ivan", "Leo", 10, 8, 1990);
            root = Insert(root, "Abramov", "Oleg", "Aries", 5, 4, 1985);
            root = Insert(root, "Petrov", "Petro", "Virgo", 15, 9, 1992);

            // Assert: Перевіряємо структуру BST
            Assert::IsNotNull(root);
            Assert::AreEqual(string("Ivanov"), root->lastName);

            // "Abramov" має бути ліворуч від "Ivanov" (A < I)
            Assert::IsNotNull(root->left);
            Assert::AreEqual(string("Abramov"), root->left->lastName);

            // "Petrov" має бути праворуч від "Ivanov" (P > I)
            Assert::IsNotNull(root->right);
            Assert::AreEqual(string("Petrov"), root->right->lastName);

            // Очищення пам'яті
            DeleteTree(root);
        }
    };
}