#include <vector>
#include <deque>
#include <list>
#include <string>

template <template <typename...> class ContainerPolicy>
class DataStore {
    ContainerPolicy<int> m_ids;
    ContainerPolicy<double> m_values;
    ContainerPolicy<std::string> m_names;
public:
    void add(int id, double value, const std::string& name)
    {
        m_ids.push_back(id);
        m_values.push_back(value);
        m_names.push_back(name);
    }
};

int main()
{
    DataStore<std::vector> ds1;
    DataStore<std::deque> ds2;
    DataStore<std::list> ds3;

    ds1.add(1, 3.14, "Necati");
    ds2.add(2, 2.71, "Nefes");
    ds3.add(3, 1.41, "Poyraz");
}
