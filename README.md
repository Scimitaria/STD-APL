# STD-APL
APL for people with normal keyboards.  

Note that operators must be escaped with `$` to be replaced.  
For example, `$<-` becomes `←`.  

Deploy with `update_system_copy`  

Example files can be found in `STD/`, while their proper APL outputs are in `out/`.  

## Args

`-o`: specify an output file (default `out.apl`)
Usage: `./a.out -o script.apl commands.apl`

`-e`: execute the script with Gnu Apl
Usage: `./a.out -e commands.apl`
