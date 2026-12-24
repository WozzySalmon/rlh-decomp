"""smb.py: helpers for a sweep script: split(NAME) = (header comment, rest) of src/NAME.c; both(NAME, TAG, text) adds the C and the C++ version to V"""
from tryv import *
from al import asweep,put,aone
import itertools,sys
def split(n):
    t=src(n); i=t.index('*/')+3; return t[:i],t[i:].lstrip('\n')
V={}
def both(n,k,t): V[n,k]=t; V[n,k+'x']=as_cxx(t)
