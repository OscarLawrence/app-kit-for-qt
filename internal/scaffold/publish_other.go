//go:build !linux && !darwin && !windows

package scaffold

import "errors"

func renameExclusive(source, destination string) error {
	return errors.New("atomic no-overwrite publication is unavailable on this platform")
}
