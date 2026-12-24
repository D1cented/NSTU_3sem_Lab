package main

import (
	"errors"
	"fmt"
	"io"
	"os"

	"lr3/internal/storage"
)

func printValues(out io.Writer, title string, values []string) {
	fmt.Fprintf(out, "%s: [", title)
	for i, value := range values {
		if i > 0 {
			fmt.Fprint(out, ", ")
		}
		fmt.Fprint(out, value)
	}
	fmt.Fprintln(out, "]")
}

func printDatabase(out io.Writer, db *storage.Database) {
	printValues(out, "Array", db.Array.Values())
	printValues(out, "Singly list", db.SinglyList.Values())
	printValues(out, "Doubly list", db.DoublyList.Values())
	printValues(out, "Stack (top -> bottom)", db.Stack.Values())
	printValues(out, "Queue (front -> back)", db.Queue.Values())
	fmt.Fprint(out, "Hash table: ")
	for _, entry := range db.HashTable.Entries() {
		fmt.Fprintf(out, "%s=%s ", entry.Key, entry.Value)
	}
	fmt.Fprintln(out)
	printValues(out, "Tree (level order)", db.Tree.LevelOrder())
}

func run(args []string, out io.Writer) error {
	if len(args) != 2 {
		return errors.New("usage: lr3_go demo <file.txt> | show <file.txt>")
	}
	command, path := args[0], args[1]
	switch command {
	case "demo":
		db := storage.NewDatabase()
		db.FillDemo()
		if err := db.SaveText(path); err != nil {
			return err
		}
		printDatabase(out, db)
		return nil
	case "show":
		db, err := storage.LoadText(path)
		if err != nil {
			return err
		}
		printDatabase(out, db)
		return nil
	default:
		return errors.New("unknown command; use demo or show")
	}
}

func main() {
	if err := run(os.Args[1:], os.Stdout); err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
}
