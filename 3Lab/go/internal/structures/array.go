package structures

// DynamicArray is a growable array of strings.
type DynamicArray struct {
	data []string
}

func NewArray() *DynamicArray {
	return &DynamicArray{data: make([]string, 0)}
}

func (a *DynamicArray) PushBack(value string) {
	a.data = append(a.data, value)
}

func (a *DynamicArray) Insert(index int, value string) error {
	if index < 0 || index > len(a.data) {
		return ErrIndex
	}
	a.data = append(a.data, "")
	copy(a.data[index+1:], a.data[index:len(a.data)-1])
	a.data[index] = value
	return nil
}

func (a *DynamicArray) Get(index int) (string, error) {
	if index < 0 || index >= len(a.data) {
		return "", ErrIndex
	}
	return a.data[index], nil
}

func (a *DynamicArray) Delete(index int) error {
	if index < 0 || index >= len(a.data) {
		return ErrIndex
	}
	copy(a.data[index:], a.data[index+1:])
	a.data[len(a.data)-1] = ""
	a.data = a.data[:len(a.data)-1]
	return nil
}

func (a *DynamicArray) Set(index int, value string) error {
	if index < 0 || index >= len(a.data) {
		return ErrIndex
	}
	a.data[index] = value
	return nil
}

func (a *DynamicArray) Len() int {
	return len(a.data)
}

func (a *DynamicArray) Values() []string {
	result := make([]string, len(a.data))
	copy(result, a.data)
	return result
}

func (a *DynamicArray) Clear() {
	a.data = a.data[:0]
}
