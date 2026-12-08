
#!/usr/bin/env python

# <<< Description >>> #
#   Script Name : AWorld Shell
#   All Rights : CPU Group, SD Team, SoC Dept., ASICLAND Co., Ltd
#
#   [Dev Creator]
#   Name : Tony Do
#   Date : 2024.04.17
#   E-mail : vanhuong.do@asicland.com
#   
#   [Last Modfier]
#   Name : Matt Woo
#   Date : 2024.03.22
#   E-mail : mattwoo@asicland.com
#
#   [Version History]
#   v.1.0 - Initialize script.
#   v.2.0 - Modify output form for AWM Command Window and add comments.
#   v.3.0 - New structure AWM


# <<< Import >>> #
import sys
import os
import getopt
import re



# <<< Variable >>> #
script_version = 'v.3.0'



# <<< Function - System >>> #
def sysCmd ( cmd, disp=0 ):
    sysCmd = str(cmd)

    os.system(sysCmd)



# <<< Function - List - Directory >>> #
def dirList (path):
    d = os.listdir(path)
    return d



# <<< Function - Change Directory >>> #
def cd (path):
    if(fPathExist(path)):
        os.chdir(path)

    else:
        print ('[ ERROR ] | AWorld Shell | Can\'t find directory (' + path + ').')
        print ('\n')
        sys.exit(1)



# <<< Function - Get Current Directory >>> #
def cwd ():
    return os.getcwd()



# <<< Function - Check - Directory >>> #
def pathExist( path ):
    return os.path.exists(path)



# <<< Function - Find - Project.py >>> #
def findProject ():
    prj = 'project.py'
    found = 0
    pathList = re.split('/', cwd())

    del pathList[0]

    for i in range( len(pathList) ):
        n = len(pathList) - i
        s = ''

        for j in range(n):
            s = '%s/%s' % (s, pathList[j])

        path = '%s/%s' % (s, prj)

        if ( pathExist(path)):
            found = 1
            ENV = os.environ
            ENV['PRJROOT']    = s
            ENV['PRJ_ROOT']   = s
            ENV['PRJ_DESIGN'] = s +'/designs'
            ENV['PRJ_LIB']    = s + '/library'
            ENV['PRJ_SCRIPT'] = s + '/script'

            break

    if ( found == 1 ):
        sys.path.append(s)

        return True

    else:
        return False



# <<< Function - Change Arguments to String >>> #
def arg2str ( sysArgv, st=1 ):
    s = ''

    for i in range (len(sysArgv) - st):
        tmp = sysArgv[i+st]

        if(re.search('^--\w+=', tmp)):
            for m in re.finditer ('^--\w+=', tmp):
                t = m.group(0) + '"' + tmp[m.end():] + '"'

                break

            s = '%s %s' % ( s, t )

        else:
            s = '%s %s' % ( s, sysArgv[i+st] )

    return s



# <<< Function - Main >>> #
if __name__ == "__main__":
    debug = False
    cmd = re.sub('\n',' ', arg2str(sys.argv))

    if(findProject()):
        ENV = os.environ
        ENV['PYTHONDONTWRITEBYTECODE'] = '1'

        from project import *

        sysCmd(cmd)

    else:
        print ('[ ERROR ] | AWorld Shell | Can\'t find \'project.py\' file.')
        print ('\n')
        sys.exit(1)
