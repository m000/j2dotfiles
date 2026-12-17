import itertools
import os
import re
from shutil import which

# Check ansible's extra filters for inspiration:
#   https://github.com/ansible/ansible/tree/devel/lib/ansible/plugins/filter


### Path filters ####################################################
path_basename = os.path.basename
path_dirname = os.path.dirname
path_expand = lambda p: os.path.expandvars(os.path.expanduser(p))
path_join = lambda l: None if not all(l) else os.path.join(*l)

### Shell filters ###################################################
# sh_quote, sh_expand, sh_expanduser and sh_expandvars are built into jj2.

def sh_quote_tidy(s):
    ''' Quotes s for the shell, like sh_quote, in the form that needs the
        fewest escapes: no quotes, single quotes, or else double quotes.
    '''
    s = str(s)
    dq_special = '\\"$`'
    n_sq = s.count("'")
    n_dq = sum(s.count(c) for c in dq_special)
    if s and not re.search(r'[^\w@%+=:,./-]', s, re.ASCII):
        return s
    if n_sq == 0:
        return "'%s'" % s
    if n_dq < n_sq and '!' not in s:
        return '"%s"' % ''.join('\\' + c if c in dq_special else c for c in s)
    return "\\'".join("'%s'" % p if p else '' for p in s.split("'"))

### Debug filters ###################################################
debug_type = lambda x: type(x)

### Misc filters ####################################################
combinations = lambda x, n: itertools.combinations(x, n)
permutations = lambda x, n: itertools.permutations(x, n)

def hr(text=None, width=80, fill='#'):
    ''' Creates an ascii horizontal ruler.
    '''
    if text:
        return ('%s %s ' % (3*fill, text)).ljust(width, fill)
    else:
        return ''.ljust(width, fill)

def bool(var=None, true_=None, false_=None):
    ''' Evaluates var to true or false.
    '''
    if var:
        return ('%s' % (true_ if true_ is not None else str(True).lower()))
    else:
        return ('%s' % (false_ if false_ is not None else str(False).lower()))

def sh_which(b):
    ''' Wrapper around shutil.which that raises if b is not found.
    '''
    bpath = which(b)
    if bpath is None:
        raise FileNotFoundError('Executable %r not found in the shell path.' % (b,))
    return bpath

# vim:set tabstop=4 softtabstop=4 expandtab:
