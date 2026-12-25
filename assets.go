// Package appkit embeds the files that the CLI writes into generated projects
// and installed skills. It lives at the repository root because go:embed cannot
// reach outside the package directory.
package appkit

import "embed"

//go:embed all:templates/application skills/make-qt-app/SKILL.md .github/workflows/build.yml
//go:embed tools/scaffold/snapshot/kit.zip tools/scaffold/snapshot/manifest.json
var Files embed.FS
