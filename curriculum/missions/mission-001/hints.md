# Hints

1. The log has the text `job=nightly` somewhere inside it, not necessarily in its name.
2. `grep -rl job=nightly server` prints the names of files that contain it.
3. Move it with `mv`, giving the full new path `server/var/log/nightly.log`.
4. Check with `ls server/var/log` and `cat server/var/log/nightly.log`.
