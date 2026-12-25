package scaffold

import (
	"bytes"
	"encoding/json"
	"errors"
)

type member struct {
	key   string
	value json.RawMessage
}

// object decodes a JSON object, keeping the order of its members.
func object(data []byte) ([]member, error) {
	decoder := json.NewDecoder(bytes.NewReader(data))
	if token, err := decoder.Token(); err != nil || token != json.Delim('{') {
		return nil, errors.New("presets must be a JSON object")
	}
	var members []member
	for decoder.More() {
		key, err := decoder.Token()
		if err != nil {
			return nil, err
		}
		var value json.RawMessage
		if err := decoder.Decode(&value); err != nil {
			return nil, err
		}
		members = append(members, member{key.(string), value})
	}
	return members, nil
}

// mergePresets appends each of the fragment's preset lists to the base file's.
func mergePresets(base, fragment []byte) ([]byte, error) {
	members, err := object(base)
	if err != nil {
		return nil, err
	}
	added, err := object(fragment)
	if err != nil {
		return nil, err
	}
	for _, extra := range added {
		index := -1
		for i := range members {
			if members[i].key == extra.key {
				index = i
			}
		}
		if index < 0 {
			return nil, errors.New("presets have no list named " + extra.key)
		}
		var list, more []json.RawMessage
		if err := json.Unmarshal(members[index].value, &list); err != nil {
			return nil, err
		}
		if err := json.Unmarshal(extra.value, &more); err != nil {
			return nil, err
		}
		var joined bytes.Buffer
		joined.WriteByte('[')
		for i, item := range append(list, more...) {
			if i > 0 {
				joined.WriteByte(',')
			}
			joined.Write(item)
		}
		joined.WriteByte(']')
		members[index].value = joined.Bytes()
	}
	var compact bytes.Buffer
	compact.WriteByte('{')
	for i, item := range members {
		if i > 0 {
			compact.WriteByte(',')
		}
		key, err := json.Marshal(item.key)
		if err != nil {
			return nil, err
		}
		compact.Write(key)
		compact.WriteByte(':')
		if err := json.Compact(&compact, item.value); err != nil {
			return nil, err
		}
	}
	compact.WriteByte('}')
	var indented bytes.Buffer
	if err := json.Indent(&indented, compact.Bytes(), "", "  "); err != nil {
		return nil, err
	}
	indented.WriteByte('\n')
	return indented.Bytes(), nil
}
