<a name="readme-top"></a>

#

## Output

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++23 -O3 starter.cpp -o assign5 -lpthread

kb24850@morpheus:~/cs6850-sum25$ ./assign5 64

Processing input1.txt with 5 item(s)

Threads     Opt1(ms)     Opt2(ms)

      1         0.40         0.18
      
      2         0.29         0.29
      
      4         0.44         0.36
      
      8         0.53         0.75
      
     16         0.43         0.91
     
     32         0.39         0.91
     
     64         0.44         0.86
     
Optimal weight: 8

Optimal value: 15

Processing input2.txt with 13 item(s)

Threads     Opt1(ms)     Opt2(ms)

      1         0.18         0.16
      
      2         0.19         0.21
      
      4         0.30         0.28
      
      8         0.62         0.63
      
     16         0.97         1.30
     
     32         1.03         2.61
     
     64         1.07         4.22
     
Optimal weight: 144

Optimal value: 194

Processing input3.txt with 24 item(s)

Threads     Opt1(ms)     Opt2(ms)

      1        90.77        90.92
      
      2        55.62        46.57
      
      4        49.84        37.24
      
      8        36.91        34.40
      
     16        39.29        39.51
     
     32        46.83        36.32
     
     64        56.45        37.78
     
Optimal weight: 398

Optimal value: 501

Processing input4.txt with 28 item(s)

Threads     Opt1(ms)     Opt2(ms)

      1      1111.89      1112.22
      
      2       589.34       586.03
      
      4       585.86       307.17
      
      8       584.55       306.85
      
     16       571.88       310.39
     
     32       583.48       321.89
     
     64       568.92       309.76
     
Optimal weight: 546

Optimal value: 638

Processing input5.txt with 33 item(s)

Threads     Opt1(ms)     Opt2(ms)

      1     34795.33     34775.92
      
      2     17624.79     18350.59
      
      4     17514.08      9228.52
      
      8     17610.74      8907.83
      
     16     17525.05      9023.29
     
     32     17590.83      9379.97
     
     64     17509.37      9110.67
     
Optimal weight: 562

Optimal value: 705

kb24850@morpheus:~/cs6850-sum25$


## Running the Program

Compile with:

```bash
g++ -std=c++23 -O3 starter.cpp -o assign5 -lpthread
```

Run the program with the desired number of threads and optional input files:

```bash
./assign5 64

```

If no input files are specified the program automatically processes
`input1.txt` through `input5.txt` using thread counts 1, 2, 4, 8, 16, 32 and 64
(up to the provided maximum).

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right"><a href="#readme-top">back to top</a></p>

