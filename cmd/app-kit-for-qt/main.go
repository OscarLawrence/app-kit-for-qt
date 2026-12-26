// Command app-kit-for-qt generates standalone Qt projects and installs the
// agent skill.
package main

import (
	"errors"
	"flag"
	"fmt"
	"io"
	"os"
	"strings"

	appkit "github.com/OscarLawrence/app-kit-for-qt"
	"github.com/OscarLawrence/app-kit-for-qt/internal/doctor"
	"github.com/OscarLawrence/app-kit-for-qt/internal/scaffold"
)

// version is set by the release build script.
var version = "dev"

const usage = `usage: app-kit-for-qt <command> [options]

commands:
  new <slug> --display-name NAME   generate a project in an existing parent directory
  install-skill --skills-dir PATH  install the skill into an existing skills directory
  doctor [--platforms LIST]        check the tools and SDKs needed to build
  verify-snapshot                  verify the bundled toolkit sources
  version                          print the CLI and toolkit versions

Run "app-kit-for-qt <command> --help" for its options.
`

type usageError struct{ error }

// parse accepts flags before and after positional arguments.
func parse(flags *flag.FlagSet, args []string, wanted ...string) ([]string, error) {
	var positional []string
	flags.SetOutput(io.Discard)
	for {
		if err := flags.Parse(args); err != nil {
			if errors.Is(err, flag.ErrHelp) {
				fmt.Printf("usage: app-kit-for-qt %s %s\n", flags.Name(), strings.Join(wanted, " "))
				flags.SetOutput(os.Stdout)
				flags.PrintDefaults()
				return nil, flag.ErrHelp
			}
			return nil, usageError{err}
		}
		if flags.NArg() == 0 {
			break
		}
		positional = append(positional, flags.Arg(0))
		args = flags.Args()[1:]
	}
	if len(positional) != len(wanted) {
		return nil, usageError{fmt.Errorf("%s takes %d argument(s), got %d", flags.Name(), len(wanted), len(positional))}
	}
	return positional, nil
}

func run(args []string) error {
	if len(args) == 0 {
		return usageError{errors.New("a command is required\n" + usage)}
	}
	command, args := args[0], args[1:]
	if command == "--version" {
		command = "version"
	}
	flags := flag.NewFlagSet(command, flag.ContinueOnError)
	switch command {
	case "help", "-h", "--help":
		fmt.Print(usage)
		return nil
	case "new":
		var o scaffold.Options
		flags.StringVar(&o.DisplayName, "display-name", "", "name shown to users (required)")
		flags.StringVar(&o.AppID, "app-id", "", "reverse-DNS identifier (default: dev.nativeappkit.<slug with underscores>)")
		flags.StringVar(&o.QMLURI, "qml-uri", "", "application QML namespace (default: App.<slug with underscores>)")
		flags.StringVar(&o.License, "license", "proprietary", "license of the new application: proprietary or mit")
		flags.StringVar(&o.CopyrightHolder, "copyright-holder", "", "name written into the application LICENSE")
		flags.StringVar(&o.Platforms, "platforms", "desktop", "comma-separated targets: desktop (required), android, ios")
		flags.StringVar(&o.Parent, "parent", ".", "existing directory to create the project in")
		positional, err := parse(flags, args, "<slug>")
		if err != nil {
			return err
		}
		// An explicitly empty value is a mistake, not a request for the default.
		empty := ""
		flags.Visit(func(f *flag.Flag) {
			if f.Value.String() == "" {
				empty = f.Name
			}
		})
		if empty != "" {
			return usageError{fmt.Errorf("--%s must not be empty", empty)}
		}
		if o.DisplayName == "" {
			return usageError{errors.New("--display-name is required")}
		}
		o.Slug = positional[0]
		destination, err := scaffold.Generate(appkit.Files, o)
		if err != nil {
			return err
		}
		fmt.Println(destination)
	case "install-skill":
		directory := flags.String("skills-dir", "", "existing skills directory (required)")
		if _, err := parse(flags, args); err != nil {
			return err
		}
		if *directory == "" {
			return usageError{errors.New("--skills-dir is required")}
		}
		executable, err := os.Executable()
		if err != nil {
			return err
		}
		destination, err := scaffold.InstallSkill(appkit.Files, *directory, executable)
		if err != nil {
			return err
		}
		fmt.Println(destination)
	case "doctor":
		platforms := flags.String("platforms", "desktop", "comma-separated targets: desktop (required), android, ios")
		if _, err := parse(flags, args); err != nil {
			return err
		}
		selected, err := scaffold.SelectPlatforms(*platforms)
		if err != nil {
			return err
		}
		if !doctor.Run(os.Stdout, doctor.Host(), selected) {
			return errors.New("required tools or SDKs are missing")
		}
	case "verify-snapshot", "version":
		if _, err := parse(flags, args); err != nil {
			return err
		}
		snapshot, err := scaffold.LoadSnapshot(appkit.Files)
		if err != nil {
			return err
		}
		m := snapshot.Manifest
		if command == "version" {
			fmt.Printf("app-kit-for-qt %s (toolkit %s)\n", version, m.Version)
		} else {
			fmt.Printf("%s (%s): %d verified files\n", m.Version, m.Commit, len(snapshot.Contents))
		}
	default:
		return usageError{fmt.Errorf("unknown command %q\n%s", command, usage)}
	}
	return nil
}

func main() {
	err := run(os.Args[1:])
	if err == nil || errors.Is(err, flag.ErrHelp) {
		return
	}
	fmt.Fprintf(os.Stderr, "app-kit-for-qt: %v\n", err)
	var bad usageError
	if errors.As(err, &bad) {
		os.Exit(2)
	}
	os.Exit(1)
}
