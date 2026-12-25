package scaffold

import (
	"errors"
	"fmt"
	"regexp"
	"slices"
	"strconv"
	"strings"
	"time"
	"unicode"
	"unicode/utf8"
)

// Options is what a developer chooses for a new project. Empty AppID, QMLURI
// and CopyrightHolder select the documented defaults.
type Options struct {
	Slug, DisplayName, AppID, QMLURI string
	License, CopyrightHolder         string
	Platforms, Parent                string
}

// Platforms lists the targets. Desktop is always generated: it is where the
// tests run. Mobile targets add to it.
var Platforms = []string{"desktop", "android", "ios"}

var licenses = map[string][2]string{
	"proprietary": {"LicenseRef-Proprietary", "LICENSE.proprietary.in"},
	"mit":         {"MIT", "LICENSE.mit.in"},
}

var (
	slugPattern    = regexp.MustCompile(`^[a-z][a-z0-9]*(?:-[a-z0-9]+)*$`)
	segmentPattern = regexp.MustCompile(`^[A-Za-z][A-Za-z0-9_]*$`)
)

// Android package names are Java packages.
var javaKeywords = strings.Fields(`abstract assert boolean break byte case catch char class const
	continue default do double else enum extends false final finally float for goto if
	implements import instanceof int interface long native new null package private
	protected public return short static strictfp super switch synchronized this throw
	throws transient true try void volatile while`)

func windowsReserved(name string) bool {
	upper := strings.ToUpper(name)
	switch upper {
	case "CON", "PRN", "AUX", "NUL":
		return true
	}
	return len(upper) == 4 && (strings.HasPrefix(upper, "COM") || strings.HasPrefix(upper, "LPT")) &&
		upper[3] >= '1' && upper[3] <= '9'
}

// SelectPlatforms parses a comma-separated platform list into canonical order.
func SelectPlatforms(value string) ([]string, error) {
	invalid := fmt.Errorf("platforms must be a comma-separated list from: %s", strings.Join(Platforms, ", "))
	seen := map[string]bool{}
	for _, name := range strings.Split(value, ",") {
		if seen[name] || !slices.Contains(Platforms, name) {
			return nil, invalid
		}
		seen[name] = true
	}
	if !seen["desktop"] {
		return nil, errors.New("platforms must include desktop, where the project's tests run")
	}
	var selected []string
	for _, name := range Platforms {
		if seen[name] {
			selected = append(selected, name)
		}
	}
	return selected, nil
}

// oneLine reports whether text is trimmed, single-line and 1–120 characters.
func oneLine(text string) bool {
	return utf8.ValidString(text) && text != "" && text == strings.TrimSpace(text) &&
		utf8.RuneCountInString(text) <= 120 &&
		strings.IndexFunc(text, func(r rune) bool { return unicode.In(r, unicode.Cc, unicode.Zl, unicode.Zp) }) < 0
}

var (
	xmlText  = strings.NewReplacer("&", "&amp;", "<", "&lt;", ">", "&gt;")
	xmlAttr  = strings.NewReplacer("&", "&amp;", "<", "&lt;", ">", "&gt;", `"`, "&quot;", "'", "&#x27;")
	android  = strings.NewReplacer(`\`, `\\`, `"`, `\"`, "'", `\'`, "@", `\@`, "?", `\?`)
	cString  = strings.NewReplacer(`\`, `\\`, `"`, `\"`)
	plistVar = strings.NewReplacer("@", "&#64;", "$", "&#36;")
)

// values validates the options and returns the template substitutions.
func values(o Options, platforms []string) (map[string]string, error) {
	if !slugPattern.MatchString(o.Slug) || len(o.Slug) > 64 {
		return nil, errors.New("slug must be 1–64 lowercase ASCII letters/digits with single hyphen separators, starting with a letter")
	}
	if windowsReserved(o.Slug) {
		return nil, errors.New("slug is a Windows-reserved name")
	}
	stem := strings.ReplaceAll(o.Slug, "-", "_")
	appID, uri := o.AppID, o.QMLURI
	if appID == "" {
		appID = "dev.nativeappkit." + stem
	}
	if uri == "" {
		uri = "App." + stem
	}
	for _, check := range []struct {
		label, value string
		minimum      int
	}{{"app ID", appID, 3}, {"QML URI", uri, 2}} {
		parts := strings.Split(check.value, ".")
		valid := len(check.value) <= 128 && len(parts) >= check.minimum
		for _, part := range parts {
			valid = valid && segmentPattern.MatchString(part) && !windowsReserved(part)
		}
		if !valid {
			return nil, fmt.Errorf("%s must have at least %s dot-separated identifiers (letters first; ASCII letters, digits and underscores; 128 characters max)",
				check.label, strconv.Itoa(check.minimum))
		}
	}
	first := strings.ToLower(strings.Split(uri, ".")[0])
	if strings.HasPrefix(first, "qt") || strings.HasPrefix(first, "nativeappkit") {
		return nil, errors.New("QML URI must use an application-owned namespace (for example MyOrg.MyApp)")
	}
	name := o.DisplayName
	if !oneLine(name) {
		return nil, errors.New("display name must be 1–120 characters on one line without controls or surrounding whitespace")
	}
	parts := strings.Split(appID, ".")
	if slices.Contains(platforms, "android") &&
		slices.ContainsFunc(parts, func(part string) bool { return slices.Contains(javaKeywords, part) }) {
		return nil, errors.New("app ID segments must not be Java keywords when targeting Android")
	}
	holder := o.CopyrightHolder
	if holder == "" {
		holder = "[COPYRIGHT HOLDER]"
	}
	if !oneLine(holder) {
		return nil, errors.New("copyright holder must be 1–120 characters on one line without surrounding whitespace")
	}
	domain := slices.Clone(parts[:len(parts)-1])
	slices.Reverse(domain)
	mobileBlock := ""
	if len(platforms) > 1 {
		mobileBlock = "if(ANDROID OR IOS)\n    include(platforms/mobile.cmake)\n    return()\nendif()\n\n"
	}
	return map[string]string{
		"COPYRIGHT_HOLDER": holder,
		"YEAR":             strconv.Itoa(time.Now().Year()),
		"LICENSE_ID":       licenses[o.License][0],
		"SLUG":             o.Slug,
		"APP_ID":           appID,
		"DOMAIN":           strings.Join(domain, "."),
		"QML_URI":          uri,
		"QML_PATH":         strings.ReplaceAll(uri, ".", "/"),
		"STRING_NAME":      `"` + cString.Replace(name) + `"`,
		"DESKTOP_NAME":     strings.ReplaceAll(name, `\`, `\\`),
		"BUNDLE_ID":        strings.ReplaceAll(appID, "_", "-"),
		"PLIST_NAME":       plistVar.Replace(xmlAttr.Replace(name)),
		"ANDROID_NAME":     xmlText.Replace(android.Replace(name)),
		"MOBILE_BLOCK":     mobileBlock,
	}, nil
}
