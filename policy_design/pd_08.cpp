template <typename T,  template <typename> class Policy>
class Host1 {
public:
    void run()
    {
        Policy<T>::execute(); //static member function
    }
};

template <typename T, template <typename> class Policy>
class Host2 {
    Policy<T> m_policy;   // composition

public:
    void run()
    {
        m_policy.execute();
    }
};

// private inheritance
template <typename T, template <typename> class Policy>
class Host3 : private Policy<T> {
public:
    void run()
    {
        this->execute();
    }
};
