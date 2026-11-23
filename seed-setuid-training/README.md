# Environment Variables and Set-UID Programs -- CyberRangeCZ Training

A linear, graded (20-point) CyberRangeCZ Platform training built as the
hands-on companion to the SEED Labs "Environment Variable and Set-UID
Program Lab" handout. See `game_design.md` for the level-by-level
design and `ATTRIBUTION.txt` for licensing/attribution.

## Repository layout

```
topology.yml           Sandbox topology: a single "seed" host
variables.yml           APG variables -> per-sandbox unique flags
training.json           11 levels (info + access + 9 graded tasks), 20 pts
game_design.md          Design rationale, anti-cheat mechanism
ATTRIBUTION.txt         Credit to SEED Labs / Wenliang Du
LICENSE                 MIT (for this repo's own code)
provisioning/
  playbook.yml          Ansible playbook run on the "seed" host
  group_vars/all.yml    LOCAL-TESTING-ONLY fallback variable values
  files/                Static files (wrapper script, sudoers, stub lib)
  templates/            Jinja2 templates (C sources, flag files, env file)
```

## Before you import this into CyberRangeCZ Platform

1. **Pick the real SEED image.** `topology.yml` uses a placeholder
   image name (`seed-ubuntu`). Replace it with whatever your
   platform's image catalog actually calls the SEED Ubuntu image (ask
   your platform admin to import it if it isn't there yet). The
   dash-vs-zsh note referenced in Task 6's hints assumes the standard
   SEED Ubuntu VM.
2. **Confirm the default account.** The playbook assumes the image
   ships a pre-existing `seed` user with home `/home/seed`. If your
   image differs, adjust `lab_root` and the `user1` setup in
   `provisioning/playbook.yml`.
3. **Verify sudo is actually locked down after provisioning.** The
   playbook tries to strip the stock SEED VM's blanket
   `NOPASSWD: ALL` grant for `seed` automatically, but the whole
   point of Tasks 6-9 depends on students NOT having general sudo.
   Provision one sandbox and run `sudo -l -U seed` as root to confirm.
4. **Test-provision once.** Run (or let the platform run)
   `provisioning/playbook.yml` against a real sandbox and walk through
   all nine tasks yourself before releasing the pool to students --
   I've unit-tested the exploit *mechanics* (PATH hijack, the
   shell-injection, the LD_PRELOAD secure-execution behavior, and the
   capability leak) in an isolated Linux environment and they behave
   exactly as the task text and solutions describe, but I have not
   run this inside an actual CyberRangeCZ/OpenStack sandbox, so treat
   that as a final check rather than a guarantee.
5. **Variant answers.** Double-check your Platform version supports
   APG variables / `variant_answers` the way this `training.json` uses
   them (`answer_variable_name` referencing `variables.yml`); the
   naming/behavior comes from the Platform's own "APG Variables"
   documentation.

## If you want to extend this

- A second host could turn Task 6-8 into a remote scenario (e.g. an
  admin's tool exposed over SSH), but as built this is intentionally a
  single-host, fully local lab, matching the PDF it's based on.
- `provisioning/group_vars/all.yml` is for your own local testing only
  -- every "student" sandbox provisioned through the Platform gets its
  own randomly generated values from `variables.yml`, not these
  defaults.

Questions, or want the topology turned into a multi-host/network
scenario instead, a different point distribution, or French-language
level text? Just ask.
