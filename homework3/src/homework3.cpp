#include <iostream>
#include <cmath>
using namespace std;

template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;
};

template <class T>
class ChainIterator {
public:
    ChainNode<T>* cur;

    ChainIterator(ChainNode<T>* p = 0) { cur = p; }
    T& operator*() { return cur->data; }
    ChainIterator<T>& operator++() {
        cur = cur->link;
        return *this;
    }
    bool operator!=(const ChainIterator<T>& r) const { return cur != r.cur; }
};

template <class T>
class Chain {
public:
    ChainNode<T>* header;
    ChainNode<T>* last;
    static ChainNode<T>* av;

    ChainNode<T>* GetNode() {
        ChainNode<T>* x;
        if (av != 0) {
            x = av;
            av = av->link;
        }
        else {
            x = new ChainNode<T>;
        }
        return x;
    }

    Chain() {
        header = GetNode();
        header->link = header;
        last = header;
    }

    Chain(const Chain<T>& c) {
        header = GetNode();
        header->link = header;
        last = header;
        for (ChainNode<T>* p = c.header->link; p != c.header; p = p->link)
            InsertBack(p->data);
    }

    void Clear() {
        if (header->link != header) {
            last->link = av;
            av = header->link;
            header->link = header;
            last = header;
        }
    }

    ~Chain() {
        Clear();
        header->link = av;
        av = header;
    }

    Chain<T>& operator=(const Chain<T>& c) {
        if (this != &c) {
            Clear();
            for (ChainNode<T>* p = c.header->link; p != c.header; p = p->link)
                InsertBack(p->data);
        }
        return *this;
    }

    void InsertBack(const T& e) {
        ChainNode<T>* p = GetNode();
        p->data = e;
        p->link = header;
        last->link = p;
        last = p;
    }

    ChainIterator<T> Begin() const { return ChainIterator<T>(header->link); }
    ChainIterator<T> End() const { return ChainIterator<T>(header); }
};

template <class T> ChainNode<T>* Chain<T>::av = 0;

struct Term {
    int coef;
    int exp;
};

class Polynomial {
public:
    Chain<Term> poly;

    Polynomial() {}
    Polynomial(const Polynomial& a) : poly(a.poly) {}
    ~Polynomial() {}
    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) poly = a.poly;
        return *this;
    }

    void Append(int c, int e) {
        if (c == 0) return;
        Term t;
        t.coef = c;
        t.exp = e;
        poly.InsertBack(t);
    }

    Polynomial operator+(const Polynomial& b) const;
    Polynomial operator-(const Polynomial& b) const;
    Polynomial operator*(const Polynomial& b) const;
    float Evaluate(float x) const;
};

istream& operator>>(istream& is, Polynomial& x) {
    int n, c, e;
    is >> n;
    x.poly.Clear();
    for (int i = 0; i < n; i++) {
        is >> c >> e;
        x.Append(c, e);
    }
    return is;
}

ostream& operator<<(ostream& os, const Polynomial& x) {
    bool isFirst = true;
    for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it) {
        int c = (*it).coef;
        int e = (*it).exp;
        if (isFirst) {
            if (c < 0) os << "-";
        }
        else {
            if (c < 0) os << " - ";
            else os << " + ";
        }
        int a = c;
        if (a < 0) a = -a;
        if (e == 0) {
            os << a;
        }
        else {
            if (a != 1) os << a;
            os << "x";
            if (e != 1) os << "^" << e;
        }
        isFirst = false;
    }
    if (isFirst) os << 0;
    return os;
}

Polynomial Polynomial::operator+(const Polynomial& b) const {
    Polynomial c;
    ChainIterator<Term> ai = poly.Begin();
    ChainIterator<Term> bi = b.poly.Begin();
    while (ai != poly.End() && bi != b.poly.End()) {
        int ae = (*ai).exp, be = (*bi).exp;
        if (ae == be) {
            c.Append((*ai).coef + (*bi).coef, ae);
            ++ai;
            ++bi;
        }
        else if (ae > be) {
            c.Append((*ai).coef, ae);
            ++ai;
        }
        else {
            c.Append((*bi).coef, be);
            ++bi;
        }
    }
    while (ai != poly.End()) { c.Append((*ai).coef, (*ai).exp); ++ai; }
    while (bi != b.poly.End()) { c.Append((*bi).coef, (*bi).exp); ++bi; }
    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b) const {
    Polynomial neg;
    for (ChainIterator<Term> it = b.poly.Begin(); it != b.poly.End(); ++it)
        neg.Append(-(*it).coef, (*it).exp);
    return *this + neg;
}

Polynomial Polynomial::operator*(const Polynomial& b) const {
    Polynomial result;
    for (ChainIterator<Term> ai = poly.Begin(); ai != poly.End(); ++ai) {
        Polynomial temp;
        for (ChainIterator<Term> bi = b.poly.Begin(); bi != b.poly.End(); ++bi)
            temp.Append((*ai).coef * (*bi).coef, (*ai).exp + (*bi).exp);
        result = result + temp;
    }
    return result;
}

float Polynomial::Evaluate(float x) const {
    float sum = 0;
    for (ChainIterator<Term> it = poly.Begin(); it != poly.End(); ++it)
        sum += (*it).coef * pow(x, (*it).exp);
    return sum;
}

int main() {
    Polynomial a, b;
    cout << "輸入 a（項數 係數 次方 ...）：";
    cin >> a;
    cout << "輸入 b：";
    cin >> b;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a(2) = " << a.Evaluate(2) << endl;
    Polynomial c(a);
    cout << "複製建構子 c(a)：c = " << c << endl;
    c = b;
    cout << "賦值運算子 c = b：c = " << c << endl;
    Polynomial& r = c;
    c = r;
    cout << "自我賦值 c = c：c = " << c << endl;
    cout << "確認 a、b 沒被改到：a = " << a << "，b = " << b << endl;
    return 0;
}