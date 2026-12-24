package structures

import "errors"

var (
	ErrEmpty    = errors.New("structure is empty")
	ErrNotFound = errors.New("element not found")
	ErrIndex    = errors.New("index out of range")
)
