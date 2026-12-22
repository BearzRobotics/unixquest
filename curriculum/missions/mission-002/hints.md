# Hints

1. Start with `ls -l site site/keys site/public` and compare the modes with the mission list.
2. A script needs the execute bit. `chmod 755 site/deploy.sh` (or `chmod u+x,go+rx`).
3. The key: `chmod 600 site/keys/deploy.key`.
4. The page and its folder: `chmod 644 site/public/index.html` and `chmod 755 site/public`.
5. Check again with `ls -l` and `ls -ld`.
