#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/dictionary.hpp>
#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/pair.hpp>
#include <moss/string.hpp>
#include <moss/text.hpp>

namespace moss
{

/// AVL tree. Keys stay ordered, and every node keeps its subtrees within one height.
/// @tparam K Key type. Supplies compareTo.
/// @tparam V Value type. Default-constructed for a missing key.
template <typename K, typename V>
class BinarySearchTree : public Dictionary<K, V>, public Object<BinarySearchTree<K, V>>
{
private:
    // One entry, its children, its parent, and the height of this subtree.
    struct Node
    {
        Pair<K, V> entry;
        Node* left;
        Node* right;
        Node* parent;
        size_t height;
    };

    Node* root;
    size_t elementCount;

    void leaveEmpty()
    {
        // Drop the nodes without releasing them.
        this->root = nullptr;
        this->elementCount = 0;
    }

    void clearNode(Node* node)
    {
        // Release the left subtree, the right subtree, then this node.
        if (node == nullptr)
        {
            return;
        }

        this->clearNode(node->left);
        this->clearNode(node->right);
        delete node;
    }

    void clear()
    {
        this->clearNode(this->root);
        this->leaveEmpty();
    }

    size_t heightOf(const Node* node) const
    {
        // A missing child has height zero.
        if (node == nullptr)
        {
            return 0;
        }

        return node->height;
    }

    void refresh(Node* node)
    {
        size_t left = this->heightOf(node->left);
        size_t right = this->heightOf(node->right);
        node->height = 1 + (left > right ? left : right);
    }

    int balanceOf(const Node* node) const
    {
        size_t left = this->heightOf(node->left);
        size_t right = this->heightOf(node->right);

        // Compare the heights before subtracting so an unsigned difference cannot wrap.
        if (left > right)
        {
            return static_cast<int>(left - right);
        }

        if (right > left)
        {
            return 0 - static_cast<int>(right - left);
        }

        return 0;
    }

    void replaceChild(Node* parent, Node* current, Node* next)
    {
        // Point the parent, or the root, at the replacement subtree.
        if (parent == nullptr)
        {
            this->root = next;
        }
        else if (parent->left == current)
        {
            parent->left = next;
        }
        else
        {
            parent->right = next;
        }

        if (next != nullptr)
        {
            next->parent = parent;
        }
    }

    Node* rotateRight(Node* node)
    {
        // Lift the left child and hang the old root on its right.
        Node* pivot = node->left;
        Node* parent = node->parent;
        Node* transferred = pivot->right;

        pivot->right = node;
        node->parent = pivot;
        node->left = transferred;

        if (transferred != nullptr)
        {
            transferred->parent = node;
        }

        this->refresh(node);
        this->refresh(pivot);
        this->replaceChild(parent, node, pivot);
        return pivot;
    }

    Node* rotateLeft(Node* node)
    {
        // Lift the right child and hang the old root on its left.
        Node* pivot = node->right;
        Node* parent = node->parent;
        Node* transferred = pivot->left;

        pivot->left = node;
        node->parent = pivot;
        node->right = transferred;

        if (transferred != nullptr)
        {
            transferred->parent = node;
        }

        this->refresh(node);
        this->refresh(pivot);
        this->replaceChild(parent, node, pivot);
        return pivot;
    }

    Node* rebalance(Node* node)
    {
        this->refresh(node);
        int balance = this->balanceOf(node);

        // Left-heavy: rotate the left child left first when that child is right-heavy.
        if (balance > 1)
        {
            if (this->balanceOf(node->left) < 0)
            {
                this->rotateLeft(node->left);
            }

            return this->rotateRight(node);
        }

        // Right-heavy: rotate the right child right first when that child is left-heavy.
        if (balance < -1)
        {
            if (this->balanceOf(node->right) > 0)
            {
                this->rotateRight(node->right);
            }

            return this->rotateLeft(node);
        }

        return node;
    }

    Node* rebalanceUp(Node* node)
    {
        Node* current = node;

        // Refresh and rotate from this node up to the root.
        while (current != nullptr)
        {
            current = this->rebalance(current);
            current = current->parent;
        }

        return this->root;
    }

    Node* findNode(const K& key) const
    {
        Node* current = this->root;

        // Walk left or right until the key appears or the walk ends.
        while (current != nullptr)
        {
            if (key == current->entry.key)
            {
                return current;
            }

            if (key < current->entry.key)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        return nullptr;
    }

    Node* insertDefault(const K& key)
    {
        auto node = new Node{Pair<K, V>{key, V()}, nullptr, nullptr, nullptr, 1};

        // Place the first node at the root.
        if (this->root == nullptr)
        {
            this->root = node;
            this->elementCount++;
            return node;
        }

        Node* current = this->root;
        Node* parent = nullptr;

        // Walk to the empty child that should hold the key.
        while (current != nullptr)
        {
            parent = current;
            if (key < current->entry.key)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        node->parent = parent;

        if (key < parent->entry.key)
        {
            parent->left = node;
        }
        else
        {
            parent->right = node;
        }

        this->elementCount++;
        this->rebalanceUp(parent);
        return node;
    }

    Node* leftMost(Node* node) const
    {
        Node* current = node;

        // Walk to the smallest key in this subtree.
        while (current != nullptr && current->left != nullptr)
        {
            current = current->left;
        }

        return current;
    }

    Node* successor(Node* node) const
    {
        // The next key is the leftmost node of the right subtree.
        if (node->right != nullptr)
        {
            return this->leftMost(node->right);
        }

        // Otherwise walk up until this node is a left child.
        Node* current = node;
        Node* parent = node->parent;

        while (parent != nullptr && current == parent->right)
        {
            current = parent;
            parent = parent->parent;
        }

        return parent;
    }

    Node* copyNode(const Node* node, Node* parent)
    {
        // Return no node when the source subtree is empty.
        if (node == nullptr)
        {
            return nullptr;
        }

        auto copied = new Node{node->entry, nullptr, nullptr, parent, node->height};
        copied->left = this->copyNode(node->left, copied);
        copied->right = this->copyNode(node->right, copied);
        return copied;
    }

    void collect(const Node* node, ArrayList<Pair<K, V>>& entries) const
    {
        // Walk in order: left subtree, this entry, right subtree.
        if (node == nullptr)
        {
            return;
        }

        this->collect(node->left, entries);
        entries.push(node->entry);
        this->collect(node->right, entries);
    }

public:
    /// Construct an empty tree.
    BinarySearchTree()
        : root(nullptr)
        , elementCount(0)
    {
    }

    /// Release every entry.
    ~BinarySearchTree() override
    {
        this->clear();
    }

    /// Copy the entries from other.
    /// @param other Tree to copy.
    BinarySearchTree(const BinarySearchTree& other)
        : root(nullptr)
        , elementCount(other.elementCount)
    {
        this->root = this->copyNode(other.root, nullptr);
    }

    /// Replace these entries with a copy of other.
    /// @param other Tree to copy.
    /// @return This tree.
    BinarySearchTree& operator=(const BinarySearchTree& other)
    {
        // Keep the current entries when other is this tree.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current entries.
        auto copy = BinarySearchTree<K, V>(other);
        this->clear();
        this->root = copy.root;
        this->elementCount = copy.elementCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the entries from other and leave other empty.
    /// @param other Tree to take.
    BinarySearchTree(BinarySearchTree&& other)
        : root(other.root)
        , elementCount(other.elementCount)
    {
        // Leave the source holding no nodes.
        other.leaveEmpty();
    }

    /// Take the entries from other and leave other empty.
    /// @param other Tree to take.
    /// @return This tree.
    BinarySearchTree& operator=(BinarySearchTree&& other)
    {
        // Keep the current entries when other is this tree.
        if (this == &other)
        {
            return *this;
        }

        // Take the source nodes, then leave the source empty, before releasing ours.
        Node* takenRoot = other.root;
        size_t takenCount = other.elementCount;
        other.leaveEmpty();

        this->clear();
        this->root = takenRoot;
        this->elementCount = takenCount;
        return *this;
    }

    /// Return the value for key. Insert a default value when the key is absent.
    /// @param key Key to find or insert.
    /// @return The value stored for key.
    V& operator[](const K& key) override
    {
        Node* node = this->findNode(key);

        // Insert a default value when the key is absent.
        if (node == nullptr)
        {
            node = this->insertDefault(key);
        }

        return node->entry.value;
    }

    /// Return the value for key.
    /// @param key Key to find.
    /// @return The value stored for key.
    const V& operator[](const K& key) const override
    {
        Node* node = this->findNode(key);

        // Reject a missing key.
        if (node == nullptr)
        {
            throw Exception("key");
        }

        return node->entry.value;
    }

    /// Remove key and return its value.
    /// @param key Key to remove.
    /// @return The removed value.
    V remove(const K& key) override
    {
        Node* node = this->findNode(key);

        // Reject a missing key.
        if (node == nullptr)
        {
            throw Exception("key");
        }

        auto taken = static_cast<V&&>(node->entry.value);
        Node* rebalanceFrom = node->parent;

        // A node with two children takes the successor's entry, then drops the successor.
        if (node->left != nullptr && node->right != nullptr)
        {
            Node* next = this->leftMost(node->right);
            node->entry = next->entry;
            node = next;
            rebalanceFrom = node->parent;
        }

        // Hang the remaining child, if any, in this node's place.
        Node* child = node->left != nullptr ? node->left : node->right;
        this->replaceChild(node->parent, node, child);
        delete node;
        this->elementCount--;

        if (rebalanceFrom != nullptr)
        {
            this->rebalanceUp(rebalanceFrom);
        }
        else if (this->root != nullptr)
        {
            this->rebalanceUp(this->root);
        }

        return taken;
    }

    /// Report whether key is present.
    /// @param key Key to find.
    /// @return True when the key is present.
    bool contains(const K& key) const override
    {
        return this->findNode(key) != nullptr;
    }

    /// Return every entry as a list of pairs, in key order.
    /// @return A snapshot of the entries.
    ArrayList<Pair<K, V>> toList() const override
    {
        ArrayList<Pair<K, V>> entries;
        this->collect(this->root, entries);
        return entries;
    }

    /// Return how many entries the tree holds.
    /// @return The entry count.
    size_t count() const override
    {
        return this->elementCount;
    }

    /// A position in a BinarySearchTree, used to walk entries in key order.
    class Iterator
    {
    private:
        friend class BinarySearchTree;

        BinarySearchTree* tree;
        Node* node;

        Iterator(BinarySearchTree* tree, Node* node)
            : tree(tree)
            , node(node)
        {
        }

    public:
        /// Read the entry at this position.
        /// @return The entry.
        Pair<K, V>& operator*() const
        {
            return this->node->entry;
        }

        /// Advance to the next entry.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Move to the in-order successor.
            this->node = this->tree->successor(this->node);
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->node != other.node;
        }
    };

    /// A position in a const BinarySearchTree, used to walk entries in key order.
    class ConstIterator
    {
    private:
        friend class BinarySearchTree;

        const BinarySearchTree* tree;
        const Node* node;

        ConstIterator(const BinarySearchTree* tree, const Node* node)
            : tree(tree)
            , node(node)
        {
        }

    public:
        /// Read the entry at this position.
        /// @return The entry.
        const Pair<K, V>& operator*() const
        {
            return this->node->entry;
        }

        /// Advance to the next entry.
        /// @return This iterator.
        ConstIterator& operator++()
        {
            // Move to the in-order successor.
            this->node = this->tree->successor(const_cast<Node*>(this->node));
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const ConstIterator& other) const
        {
            return this->node != other.node;
        }
    };

    /// Return the position of the first entry.
    /// @return The start of the walk. Equal to end when the tree is empty.
    Iterator begin()
    {
        return Iterator(this, this->leftMost(this->root));
    }

    /// Return the position past the last entry.
    /// @return The end of the walk.
    Iterator end()
    {
        return Iterator(this, nullptr);
    }

    /// Return the position of the first entry.
    /// @return The start of the walk. Equal to end when the tree is empty.
    ConstIterator begin() const
    {
        return ConstIterator(this, this->leftMost(this->root));
    }

    /// Return the position past the last entry.
    /// @return The end of the walk.
    ConstIterator end() const
    {
        return ConstIterator(this, nullptr);
    }

    /// Report whether both trees hold the same key-value pairs.
    /// @param other Tree to compare.
    /// @return True when both trees have the same count and identical entries.
    bool equals(const BinarySearchTree<K, V>& other) const
    {
        // Reject trees with different entry counts.
        if (this->elementCount != other.elementCount)
        {
            return false;
        }

        // Verify every key maps to an equal value in other.
        for (const auto& entry : *this)
        {
            if (!other.contains(entry.key) || !(other[entry.key] == entry.value))
            {
                return false;
            }
        }

        return true;
    }

    /// Hash this tree from its entries, independent of tree shape.
    /// @return The combined entry hash.
    size_t hash() const
    {
        size_t hashed = 0;

        // Sum each entry hash so the result depends only on the stored pairs.
        for (const auto& entry : *this)
        {
            hashed += Object<BinarySearchTree<K, V>>::hashOf(entry);
        }

        return hashed;
    }

    /// Format this tree in key order as "{key: value, ...}".
    /// @return The formatted dictionary text.
    String toString() const
    {
        // Format each entry as "key: value" and join with ", " inside braces.
        ArrayList<String> parts;

        for (const auto& entry : *this)
        {
            parts.push(String::of(entry.key) + String(": ") + String::of(entry.value));
        }

        return String("{") + joinStrings(parts, String(", ")) + String("}");
    }
};

}
