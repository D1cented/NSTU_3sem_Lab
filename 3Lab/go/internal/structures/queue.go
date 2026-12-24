package structures

// Queue takes the first element.
type Queue struct {
	items []string
}

func NewQueue() *Queue {
	return &Queue{items: make([]string, 0)}
}

func (q *Queue) Push(value string) {
	q.items = append(q.items, value)
}

func (q *Queue) Pop() (string, error) {
	if len(q.items) == 0 {
		return "", ErrEmpty
	}
	value := q.items[0]
	q.items = q.items[1:]
	return value, nil
}

func (q *Queue) Peek() (string, error) {
	if len(q.items) == 0 {
		return "", ErrEmpty
	}
	return q.items[0], nil
}

func (q *Queue) Values() []string {
	result := make([]string, len(q.items))
	copy(result, q.items)
	return result
}

func (q *Queue) Len() int {
	return len(q.items)
}

func (q *Queue) Clear() {
	q.items = q.items[:0]
}
