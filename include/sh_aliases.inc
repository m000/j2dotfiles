{% from 'include/jinja2_macros.inc' import alias, shfunc %}
{{ "Generic aliases" | hr }}
### job control
{{ alias('STOP', 'killall -STOP') }}
{{ alias('CONT', 'killall -CONT') }}
### text manipulation
{{ alias('lnmerge', 'tr "\\n" " "') }}
{% call shfunc('titlecase') %}sed -r 's/((^|[[:blank:]])[[:alpha:]])([[:alpha:]]*)/\U\1\L\3/g'{% endcall %}
{% call shfunc('sigmafix') %}sed -r 's/σ([^[:alpha:]]|$)/ς\1/g'{% endcall %}
{% if 'clip.exe' is installed %}
{{ alias('clip', 'clip.exe') }}
{{ alias('pbcopy', 'clip.exe') }}
{% endif %}
### program-specific shorthands
{{ alias('gvimt', 'gvim --remote-tab') }}
{{ alias('nyancat', 'telnet nyancat.dakko.us') }}
{{ alias('svnup', 'svn up --ignore-externals') }}
{{ alias('ts', 'date +"%Y-%m-%d %H:%M:%S"') }}
{# nvim is in a path that tools.inc adds, so it is not looked up at render time. #}
{{ alias('vi', 'nvim' if path.nvim is dir else 'vim', needs=false) }}
{# on mac: sudo ln -s "/Applications/Sublime Text.app/Contents/SharedSupport/bin/subl" /usr/local/bin/ #}
{{ alias('slt', 'subl -a') }}
### misc
{{ alias('csp', 'claude-session-purge')}}
{{ alias('uuid4', 'python3 -c "import uuid; print(uuid.uuid4())"') }}
{% call alias('json2yaml') %}
python3 -c 'import json, sys, ruamel.yaml as Y; Y.YAML().dump(json.load(sys.stdin), sys.stdout)'
{% endcall %}
{% call shfunc('yaml2json') %}
python3 -c 'import json, os, sys, ruamel.yaml as Y; print(json.dumps(Y.YAML(typ="safe").load(sys.stdin), indent=int(os.getenv("JSON_INDENT") or 2)))'
{% endcall %}
{% call shfunc('jsonl2json') %}
awk 'BEGIN{print "["} {printf("%s%s", (NR > 1 ? ",\n" : ""), $0)} END{ print "\n]"}'
{% endcall %}

{{ "OS-specific aliases for %s" | format(os.type) | hr }}
{% if os.type == "osx" %}
{{ alias('ldd', 'otool -L') }}
{{ alias('ls', 'ls --color=tty') }}
{{ alias('m', 'make -j $(sysctl -n hw.ncpu)') }}
{{ alias('top', 'top -o cpu') }}
{% elif os.type == "linux" %}
{{ alias('open', 'xdg-open') }}
{{ alias('m', 'make -j $(nproc)') }}
{% elif os.type == "bsd" %}
{{ alias('make', 'gmake') }}
{% endif %}

{{ "Host-specific aliases for %s" | format(hostid) | hr }}
{% if hostid == "The-Shrine-osx" %}
{{ alias('tagit', "open -a 'The Tagger'") }}
{{ alias('xpra', '/Applications/Xpra.app/Contents/MacOS/Xpra') }}
{% else %}
# nothing yet!
{% endif %}

{#
# vim:ft=sh
-#}
