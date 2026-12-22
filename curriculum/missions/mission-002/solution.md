# Solution

In the disposable lab only:

```console
$ chmod 755 site/deploy.sh
$ chmod 600 site/keys/deploy.key
$ chmod 644 site/public/index.html
$ chmod 755 site/public
```

Then check one of them. The exact owner, size and date on your computer differ; only the first
column matters here:

```text
$ ls -l site/deploy.sh
-rwxr-xr-x 1 lab lab 31 Jan  1  2026 site/deploy.sh
```
