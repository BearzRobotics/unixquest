# Solution

In the disposable lab only:

```console
$ cut -d' ' -f1 access.log | sort -u > visitors.txt
$ cut -d' ' -f1 access.log | sort | uniq -c | sort -rn | head -n 1 | sed 's/^ *[0-9]* //' > busiest.txt
$ grep ' 404$' access.log | tee errors.txt
10.0.0.3 GET /missing 404
10.0.0.4 GET /missing 404
$ grep ' 200$' access.log | cut -d' ' -f3 | sort -u > pages.txt
$ cut -d' ' -f1 access.log | sort -u | xargs -n 1 echo host: > hosts.txt
$ cat visitors.txt busiest.txt pages.txt hosts.txt
10.0.0.1
10.0.0.2
10.0.0.3
10.0.0.4
10.0.0.1
/404.html
/about.html
/contact
/index.html
host: 10.0.0.1
host: 10.0.0.2
host: 10.0.0.3
host: 10.0.0.4
```

Other correct pipelines exist, for example `sort -u` in place of `sort | uniq`, or
`grep ' 404$' access.log > errors.txt; cat errors.txt` does not use `tee` but gives the
same file. The checker only looks at what each file contains.
