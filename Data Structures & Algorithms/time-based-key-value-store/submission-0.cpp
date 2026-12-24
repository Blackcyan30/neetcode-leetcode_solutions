class TimeMap {
public:
    TimeMap() = default;

    void set(std::string key, std::string value, int timestamp) {
        store_[key].insert({value, timestamp});
    }

    std::string get(std::string key, int timestamp) {
        auto key_it = store_.find(key);

        if (key_it == store_.end()) {
            return "";
        }

        const auto& values = key_it->second;

        auto it = values.upper_bound({"", timestamp});

        if (it == values.begin()) {
            return "";
        }

        return std::prev(it)->value;
    }
    
private: 
    struct Value_Set {
        std::string value{};
        int timestamp{};

        bool operator<(const Value_Set& other) const {
            return timestamp < other.timestamp;
        }
    };

    std::unordered_map<std::string, std::set<Value_Set>> store_;
};
