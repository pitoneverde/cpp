#include <stack>
#include <iterator>

// NOTE: inheriting from std::stack is the simplest solution, but it doesn't have a virtual dctor.
// it is a design smell in prod (idiomatic in this ex tho, we never delete through a std::stack<T>*)
template<typename T>
class MutantStack : public std::stack<T> {	
private:
public:
	MutantStack() : std::stack<T>() {}
	MutantStack& operator=(const MutantStack& other) {
		if (this != &other)
			this->c = other.c;
		return *this;
	}
	MutantStack(const MutantStack& other) : std::stack<T>(other.c) {}
	virtual ~MutantStack() {}

	typedef typename std::stack<T>::container_type::iterator iterator;
	typedef typename std::stack<T>::container_type::const_iterator const_iterator;
	typedef typename std::stack<T>::container_type::reverse_iterator reverse_iterator;
	typedef typename std::stack<T>::container_type::const_reverse_iterator const_reverse_iterator;

	// MUST: this->c instead of plain c because c is a DEPENDENT name in a template base class
	// aka two-phase lookup (otherwise it doesn't compile)
	iterator begin() {
		return this->c.begin();
	}
	iterator end() {
		return this->c.end();
	}
	reverse_iterator rbegin() {
		return this->c.rbegin();
	}
	reverse_iterator rend() {
		return this->c.rend();
	}

	// For c++98: cbegin() etc.. don't exist, so we provide const overloads of above
	const_iterator begin() const {
		return this->c.begin();
	}
	const_iterator end() const {
		return this->c.end();
	}
	const_reverse_iterator rbegin() const {
		return this->c.rbegin();
	}
	const_reverse_iterator rend() const {
		return this->c.rend();
	}
};
