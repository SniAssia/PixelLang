"""Set child resource limits then exec the requested local command (POSIX)."""
import os,sys
from engine import child_limits
child_limits()
os.execv(sys.argv[1],sys.argv[1:])
