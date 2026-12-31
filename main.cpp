#include <iostream>
#include <string>
#include <vector>

class MessageChannel {
public:
    virtual bool Send(const std::string& text) = 0;
    virtual ~MessageChannel() = default;
};
class ConsoleChannel : public MessageChannel {
private:
    std::string prefix_;
public:
    explicit ConsoleChannel(const std::string& prefix)
        : prefix_(prefix) {}
    bool Send(const std::string& text) override {
        if (text.empty()) {
            return false;
        } else {
            std::cout << prefix_ << text << '\n';
            return true;
        }
    }
};
class HistoryChannel : public MessageChannel {
private:
    int capacity_;
    std::vector<std::string> history_;
public:
    explicit HistoryChannel(int capacity)
        : capacity_(capacity) {}
    bool Send(const std::string& text) override {
        if (text.empty()) {
            return false;
        } else if (history_.size() >= capacity_) {
            return false;
        } else {
            history_.push_back(text);
            return true;
        }
    }
    std::size_t Size() const {
       return history_.size();
    }
    const std::vector<std::string>& Items() const {
        return history_;

    }
    void Clear() {
        history_.clear();
    }
};
int SendBatch(MessageChannel& channel,
              const std::vector<std::string>& messages) {
    int count = 0;
    for (const std::string& message : messages) {
        if (channel.Send(message)) {
            ++count;
        }
    }
    return count;
}
int main () {
    std::cout << "Проверка № 1\n";
    ConsoleChannel console("[app] ");
    std::vector<std::string> messages = {"Hello", "", "Bye", "Again"};
    int batch = SendBatch(console, messages);
    std::cout << batch << '\n';

    std::cout << "Проверка № 2\n";
    HistoryChannel capacity(2);
    int history = SendBatch(capacity, messages);
    std::cout << history << '\n';
    std::cout << capacity.Size() << '\n';
    for (const std::string& item : capacity.Items()) {
        std::cout << item << '\n';
    }

    std::cout << "Проверка № 3\n";
    std::cout << capacity.Send("Late") << '\n';
    std::cout << capacity.Size() << '\n';
    for (const std::string& item : capacity.Items()) {
        std::cout << item << '\n';
    }

    std::cout << "Проверка № 4\n";
    capacity.Clear();
    capacity.Clear();
    std::cout << capacity.Size() << '\n';
    std::cout << capacity.Send("New") << '\n';

    std::cout << "Проверка № 5\n";
    HistoryChannel zero_capacity(0);
    std::cout << zero_capacity.Send("Hello") << '\n';
    std::cout << zero_capacity.Size() << '\n';

    std::cout << "Проверка № 6\n";
    std::vector<std::string> emptyMessages = {};
    int p = SendBatch(capacity, emptyMessages);
    std::cout << p << '\n';
    std::cout << capacity.Send("") << '\n';
    std::cout << capacity.Size() << '\n';
    for (const std::string& item : capacity.Items()) {
        std::cout << item << '\n';
    }

    std::cout << "Проверка № 7\n";
    HistoryChannel second_object(2);
    std::cout << second_object.Size() << '\n';
    std::cout << capacity.Size() << '\n';
    std::cout << second_object.Send("Hello") << '\n';
    for (const std::string& item : capacity.Items()) {
        std::cout << item << '\n';
    }
    for (const std::string& item : second_object.Items()) {
        std::cout << item << '\n';
    }
}