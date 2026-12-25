package scaffold

import "golang.org/x/sys/windows"

func renameExclusive(source, destination string) error {
	from, err := windows.UTF16PtrFromString(source)
	if err != nil {
		return err
	}
	to, err := windows.UTF16PtrFromString(destination)
	if err != nil {
		return err
	}
	// Without MOVEFILE_REPLACE_EXISTING an existing destination is an error.
	return windows.MoveFileEx(from, to, 0)
}
