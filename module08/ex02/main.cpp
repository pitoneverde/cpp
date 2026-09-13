#include <iostream>
#include <list>
#include <algorithm>
#include "MutantStack.hpp"

int main() {
    // --- 1. Subject's own example usage ---
    std::cout << "=== basic push/pop/top ===" << std::endl;
    MutantStack<int> mstack;
    mstack.push(5);
    mstack.push(17);
    std::cout << "top: " << mstack.top() << std::endl;      // 17
    mstack.pop();
    std::cout << "size: " << mstack.size() << std::endl;    // 1

    mstack.push(3);
    mstack.push(5);
    mstack.push(737);
    mstack.push(0);

    // --- 2. Iterate in stack order (bottom -> top) ---
    std::cout << "=== forward iteration ===" << std::endl;
    MutantStack<int>::iterator it = mstack.begin();
    MutantStack<int>::iterator ite = mstack.end();
    ++it;
    --it;
    while (it != ite) {
        std::cout << *it << " ";                            // 5 3 5 737 0
        ++it;
    }
    std::cout << std::endl;

    // --- 3. Compare against std::list (reference behavior) ---
    std::cout << "=== std::list comparison ===" << std::endl;
    std::list<int> lst(mstack.begin(), mstack.end());
    std::list<int>::iterator lit = lst.begin();
    std::list<int>::iterator lite = lst.end();
    while (lit != lite) {
        std::cout << *lit << " ";
        ++lit;
    }
    std::cout << std::endl;

    // --- 4. <algorithm> interop: search ---
    std::cout << "=== find 737 ===" << std::endl;
    MutantStack<int>::iterator found = std::find(mstack.begin(), mstack.end(), 737);
    if (found != mstack.end())
        std::cout << "found: " << *found << std::endl;
    else
        std::cout << "not found" << std::endl;

    // --- 5. Mutation through iterator must affect the stack ---
    std::cout << "=== mutate via iterator ===" << std::endl;
    *mstack.begin() = 42;
    std::cout << "bottom now: " << *mstack.begin() << ", top: " << mstack.top() << std::endl;

    // --- 6. Reverse iteration ---
    std::cout << "=== reverse iteration ===" << std::endl;
    MutantStack<int>::reverse_iterator rit = mstack.rbegin();
    MutantStack<int>::reverse_iterator rite = mstack.rend();
    while (rit != rite) {
        std::cout << *rit << " ";                           // 0 737 5 3 42
        ++rit;
    }
    std::cout << std::endl;

    // --- 7. Const iteration ---
    std::cout << "=== const iteration ===" << std::endl;
    const MutantStack<int> cstack = mstack;
    MutantStack<int>::const_iterator cit = cstack.begin();
    MutantStack<int>::const_iterator cite = cstack.end();
    while (cit != cite) {
        std::cout << *cit << " ";
        ++cit;
    }
    std::cout << std::endl;

    // --- 8. Copy preserves container contents ---
    std::cout << "=== copy construction ===" << std::endl;
    MutantStack<int> copy(mstack);
    std::cout << "copy size: " << copy.size() << ", top: " << copy.top() << std::endl;

    // --- 9. Non-int element type ---
    std::cout << "=== std::string ===" << std::endl;
    MutantStack<std::string> sstack;
    sstack.push("hello");
    sstack.push("world");
    for (MutantStack<std::string>::iterator sit = sstack.begin(); sit != sstack.end(); ++sit)
        std::cout << *sit << " ";
    std::cout << std::endl;

    // --- 10. Const stack ---
     MutantStack<int> m;
    m.push(1);
    m.push(2);
    m.push(3);

    // Should work: read-only use of a const stack via plain begin()/end()
    const MutantStack<int> cm = m;
    for (MutantStack<int>::const_iterator it = cm.begin(); it != cm.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;

    // std::find on a const stack
    MutantStack<int>::const_iterator f = std::find(cm.begin(), cm.end(), 2);
    std::cout << "found " << *f << std::endl;

    return 0;
}