# 0013: iOS device and distribution work comes last

Date: 2026-12-24. Status: accepted.

The maintainer has no Mac, Apple developer account or iOS device. Android can
be verified locally and on a phone.

- Milestone 11 closes as simulator-verified, with device and distribution
  checks deferred. It is not complete against its original criteria.
- Hosted iOS simulator tests and the unsigned device build remain part of
  later milestones. Run `ios.yml` by manual dispatch when shared or mobile code
  changes; each run needs approval.
- Text-input keyboard behavior is checked in the simulator once an app with a
  text field runs on iOS.
- Real-device install and launch, signing, a reproducible signed archive and
  IPA/TestFlight distribution wait until after Milestone 16. They must be
  verified before a release claims iOS device support (Milestone 17).

Simulator results do not establish device behavior.

*2026-12-25:* milestones were renumbered. The deferred checks now belong to
Milestone 17, public release readiness.
