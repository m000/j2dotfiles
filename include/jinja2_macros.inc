{#
    Creates an argument list from the the specified dict d.
    Order of arguments is not guarantted!
#}
{% macro args_from_dict(d, kpref='-', kvsep=' ') %}
{% for k in d %}{{ kpref }}{{ k }} {{ d[k] }}{{ ' ' if not loop.last }}{% endfor %}
{% endmacro %}

{#
    Runs a command cmd with arguments specified in d.
    Only use this if arguments order does not matter!
#}
{% macro cmd_from_dict(cmd, d, kpref='-', kvsep=' ', require_args=True) %}
{% if d %}
{{ cmd }} {{ args_from_dict(d, kpref, kvsep) }}
{% elif not require_args %}
{{ cmd }}
{% else %}
# {{ '%-40s'|format(cmd) }}# no arguments - command skipped
{% endif %}
{% endmacro %}

{#
    Emits the alias or shell function for the alias and shfunc macros below,
    or a comment when it is skipped.
#}
{% macro _shdef(kind, name, cmd, needs, when, nl) %}
{% set cmd = cmd | trim %}
{% set needs = cmd.split()[0] if needs is none else needs %}
{% set needs = [needs] if needs is string else needs %}
{% if not when %}
# {{ kind }} {{ name }}: skipped (condition not met){{ nl }}
{%- elif needs and needs is not installed %}
# {{ kind }} {{ name }}: skipped ({{ needs | reject("installed") | join(", ") }} not installed){{ nl }}
{%- elif kind == "function" %}
function {{ name }} { {{ cmd }} "$@"; }{{ nl }}
{%- else %}
alias {{ name }}={{ cmd | sh_quote_tidy }}{{ nl }}
{%- endif %}
{% endmacro %}

{#
    Emits an alias definition, or a comment when the alias is skipped.
    The command is given either as cmd, or as the body of a call block:
        {{ alias('slt', 'subl -a') }}
        {% call alias('json2yaml') %}python3 -c '...'{% endcall %}
    The body of a call block is not a Jinja2 string, so it needs no escaping.
    The alias is skipped when:
      - needs is not installed. needs is one executable or a list of them.
        It defaults to the first word of the command. Use needs=false for
        no check, e.g. for executables in a path added later by the rc file.
      - when is false.
    Executables are looked up at render time, in the path of make.
#}
{% macro alias(name, cmd=None, needs=None, when=True) %}
{{ _shdef("alias", name, caller() if caller is defined else cmd, needs, when, "\n" if caller is defined else "") }}
{%- endmacro %}

{#
    Emits a one-line shell function that runs a command with the arguments
    of the function appended. Takes the same arguments as the alias macro.
    Use it for commands that would need nested quotes as an alias: the
    command appears in the output as written.
        {% call shfunc('lower') %}tr '[:upper:]' '[:lower:]'{% endcall %}
#}
{% macro shfunc(name, cmd=None, needs=None, when=True) %}
{{ _shdef("function", name, caller() if caller is defined else cmd, needs, when, "\n" if caller is defined else "") }}
{%- endmacro %}

{#
    Dumps a list of k, v pairs as environment variable definitions.
    We use a list of pairs rather than a dict to preserve order.
#}
{% macro env_from_list(l, export=True) %}
{% for t in l %}
{{ "export " if export }}{{ t[0] }}={{ t[1] }}
{% endfor %}
{%- endmacro %}

{#
    Emits shell code that updates the contents of path-like shell
    variable varname to include the contents of list l.
    If first_item is found, items before it are prepended to varname.
    Any other items are appended to varname.
    The emitted code avoids having orphan delimiters at the beginning
    or end of the expanded variable.
#}
{% macro pathvar_update(varname, l, delim=':', first_item=None) %}
{% if (not first_item in l) or (first_item in l and l|length > 1) %}
{% with %}
    {% set before = l[0:l.index(first_item)] if first_item in l else [] %}
    {% set after = l[l.index(first_item)+1:] if first_item in l else l %}
	{{-varname}}={{ before | join(delim) -}}
	{%- if before and after -%}
		{{ delim }}"${{ varname }}"${{ '{' + varname }}:+{{ delim + '}' }}
	{%- elif before -%}
		${{ '{' + varname }}:+{{ delim + '}' }}"${{ varname }}"
	{%- elif after -%}
		"${{ varname }}"${{ '{' + varname }}:+{{ delim + '}' }}
	{%- else -%}
		{{ 0/0 }}{# unreachable - throw error just in case #}
	{%- endif -%}
	{{- after | join(delim) }}
{% endwith %}
{% endif %}
{%- endmacro %}
