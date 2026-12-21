# Solution

In the disposable lab only:

```console
$ mkdir -p projects/website/css projects/docs
$ touch projects/website/index.html projects/website/css/style.css
$ echo 'Start here.' > projects/docs/readme.txt
$ ls -R projects
projects:
docs
website

projects/docs:
readme.txt

projects/website:
css
index.html

projects/website/css:
style.css
```

A second way is to move around with `cd` and use short names:

```sh
mkdir -p projects/website/css
mkdir projects/docs
cd projects/website
touch index.html
cd css
touch style.css
cd ../../docs
echo 'Start here.' > readme.txt
```

Any route that ends with the same files is accepted. The quotes around
`Start here.` stop the shell from reading the full stop as part of a larger
word; they are not written to the file.
