// rollback operation

#include <vector>
#include <stdexcept>

struct Record {
    int id;
};

void update_index(const Record&);

void add_record(std::vector<Record>& records,
                const Record& record)
{
    records.push_back(record);

    ScopeGuard rollback{[&records] noexcept {
        records.pop_back();
    }};

    update_index(record); // May throw

    rollback.release();
}
