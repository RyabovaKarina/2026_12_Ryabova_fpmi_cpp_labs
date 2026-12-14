#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

void ForwardList::SetHead(Node* new_head) {
    head_ = new_head;
    before_head_.next_ = new_head;
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(&before_head_);
}

ForwardList::ForwardList() {}

ForwardList::ForwardList(const ForwardList& other) {
    Node* last = nullptr;
    for (Node* cur = other.head_; cur != nullptr; cur = cur->next_) {
        Node* copy = new Node(cur->value_);
        if (last == nullptr) {
            SetHead(copy);        
        } else {
            last->next_ = copy;
        }
        last = copy;             
        ++size_;   
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    for (size_t i = 0; i < count; i++) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) {
    Node* last = nullptr;
    for (int32_t x : list) {     
        Node* copy = new Node(x);
        if (last == nullptr) {
            SetHead(copy);
        } else {
            last->next_ = copy;
        }
        last = copy;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList tmp(other);
        std::swap(head_, tmp.head_);
        std::swap(size_, tmp.size_);
        std::swap(before_head_.next_, tmp.before_head_.next_);
    }
    return *this;
}

ForwardList::~ForwardList() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next_;  
        delete cur;
        cur = next;
    }
}

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = head_;
    SetHead(new_node);
    ++size_;
}

void ForwardList::PopFront() {
    if (head_ == nullptr) return;
    Node* old_head = head_;     
    SetHead(head_->next_);             
    delete old_head;              
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &before_head_;
    Node* cur = head_;
    while (cur != nullptr) {
        if (cur->value_ == value) {
            prev->next_ = cur->next_;
            delete cur;
            cur = prev->next_;
            --size_;
        } else {
            prev = cur;
            cur = cur->next_;
        }
    }
    head_ = before_head_.next_;
}

void ForwardList::Clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next_; 
        delete cur;
        cur = next;      
    }
    SetHead(nullptr);
    size_ = 0;
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* cur = head_; cur != nullptr; cur = cur->next_) {
        if (cur->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& fin) {
    for (Node* cur = head_; cur != nullptr; cur = cur->next_) {
        fin << cur->value_;
        if (cur->next_ != nullptr) fin << " ";
    }
}

int32_t ForwardList::Front() const {
    return head_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

// https://cppreference.com/cpp/container/forward_list/splice_after
// overload (1)
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (other.head_ == nullptr) {
        return;
    }

    Node* pos_node = const_cast<Node*>(pos.position_);

    Node* last = other.head_;
    while (last->next_ != nullptr) {
        last = last->next_;
    }

    last->next_ = pos_node->next_;
    pos_node->next_ = other.head_;

    size_ += other.size_;

    other.SetHead(nullptr);
    other.size_ = 0;

    SetHead(before_head_.next_);  
}

// overload (3)
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* pos_node = const_cast<Node*>(pos.position_);
    Node* prev = const_cast<Node*>(it.position_);  
    Node* moved = prev->next_;

    if (moved == nullptr || pos_node == prev || pos_node == moved) {
        return;  
    }

    prev->next_ = moved->next_;
    moved->next_ = pos_node->next_;
    pos_node->next_ = moved;

    if (&other != this) {
        ++size_;
        --other.size_;
    }

    SetHead(before_head_.next_);
    other.SetHead(other.before_head_.next_);
}

// overload (5)
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
                              ConstIterator first, ConstIterator last) {
    if (first == last) return;

    Node* pos_node = const_cast<Node*>(pos.position_);
    Node* first_node = const_cast<Node*>(first.position_);
    Node* last_node = const_cast<Node*>(last.position_);

    Node* start = first_node->next_;
    if (start == last_node) return;

    Node* end = start;
    size_t count = 1;
    while (end->next_ != last_node) {
        end = end->next_;
        ++count;
    }

    first_node->next_ = last_node;
    end->next_ = pos_node->next_;
    pos_node->next_ = start;

    if (&other != this) {
        size_ += count;
        other.size_ -= count;
    }

    SetHead(before_head_.next_);
    other.SetHead(other.before_head_.next_);
}