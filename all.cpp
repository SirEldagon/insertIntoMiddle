#include <mutex>

struct Node
{
    int value;
    Node* next;
    std::mutex* node_mutex;

    Node(int val) : value(val), next(nullptr), node_mutex(new std::mutex()) {}
};

class FineGrainedQueue
{
public:
    Node* head;
    std::mutex* queue_mutex;

    FineGrainedQueue() : head(nullptr), queue_mutex(new std::mutex()) {}

    void insertIntoMiddle(int value, int pos);
    // Другие методы...
};

void FineGrainedQueue::insertIntoMiddle(int value, int pos)
{
    Node* new_node = new Node(value);

    // Начинаем с головы
    Node* prev = head;
    Node* curr = head;

    // Блокируем голову
    prev->node_mutex->lock();

    int current_pos = 0;

    // Ищем позицию для вставки
    while (curr->next != nullptr && current_pos < pos - 1)
    {
        // Блокируем следующий узел
        curr->next->node_mutex->lock();

        // Освобождаем предыдущий
        prev->node_mutex->unlock();

        // Переходим к следующему узлу
        prev = curr;
        curr = curr->next;
        current_pos++;
    }

    // Теперь prev и curr заблокированы
    // Вставляем новый узел между prev и curr
    new_node->next = curr;
    prev->next = new_node;

    // Освобождаем блокировки
    prev->node_mutex->unlock();
    if (curr != nullptr)
        curr->node_mutex->unlock();
}
