# Solution

In the disposable lab only:

```console
$ mkdir downloads/pictures downloads/documents
$ mv downloads/*.jpg downloads/pictures
$ mv downloads/*.pdf downloads/*.txt downloads/*.csv downloads/documents
$ ls -a downloads
.
..
.hidden-config
archive.tar
documents
pictures
song.mp3
```

The order of `ls` output can differ between systems; the names are what matter.
