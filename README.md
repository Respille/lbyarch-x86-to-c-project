# x86-to-C Interface Programming Project
<b>By Christian Gendrano, S30B</b>

For this project, I coded the SAXPY operation in both C and x86-64 assembly, and I compared their execution times on vectors of various sizes.

## Comparison of Execution Times

### Raw Data

Note: The values listed in this table are execution times in seconds.

|Run #  |C (n=2^20)|x86-64 (n=2^20)|C (n=2^24)|x86-64 (n=2^24)|C (n=2^29)|x86-64 (n=2^29)|
|-------|----------|---------------|----------|---------------|----------|---------------|
|1      |0.003     |0.001          |0.039     |0.013          |0.761     |0.330          |
|2      |0.002     |0.001          |0.050     |0.022          |0.804     |0.326          |
|3      |0.003     |0.001          |0.044     |0.014          |0.795     |0.318          |
|4      |0.002     |0.001          |0.038     |0.014          |0.772     |0.326          |
|5      |0.003     |0.001          |0.041     |0.014          |0.795     |0.330          |
|6      |0.002     |0.001          |0.041     |0.015          |0.781     |0.331          |
|7      |0.003     |0.001          |0.042     |0.013          |0.779     |0.324          |
|8      |0.003     |0.001          |0.043     |0.012          |0.856     |0.325          |
|9      |0.003     |0.001          |0.047     |0.014          |0.850     |0.323          |
|10     |0.003     |0.001          |0.049     |0.022          |0.836     |0.319          |
|11     |0.003     |0.001          |0.050     |0.020          |0.782     |0.324          |
|12     |0.003     |0.000          |0.042     |0.015          |0.781     |0.322          |
|13     |0.003     |0.001          |0.042     |0.015          |0.780     |0.322          |
|14     |0.003     |0.001          |0.048     |0.014          |0.789     |0.324          |
|15     |0.003     |0.000          |0.050     |0.014          |0.825     |0.322          |
|16     |0.002     |0.001          |0.043     |0.020          |0.833     |0.321          |
|17     |0.003     |0.001          |0.049     |0.016          |0.853     |0.324          |
|18     |0.003     |0.001          |0.050     |0.019          |0.796     |0.324          |
|19     |0.003     |0.001          |0.047     |0.014          |0.837     |0.323          |
|20     |0.003     |0.001          |0.048     |0.020          |0.811     |0.319          |
|21     |0.003     |0.001          |0.048     |0.015          |0.820     |0.322          |
|22     |0.003     |0.001          |0.042     |0.014          |0.783     |0.321          |
|23     |0.002     |0.001          |0.049     |0.015          |0.807     |0.321          |
|24     |0.003     |0.002          |0.044     |0.015          |0.795     |0.327          |
|25     |0.004     |0.001          |0.049     |0.015          |0.795     |0.355          |
|26     |0.003     |0.001          |0.049     |0.019          |0.796     |0.323          |
|27     |0.003     |0.001          |0.051     |0.014          |0.846     |0.322          |
|28     |0.003     |0.001          |0.048     |0.014          |0.848     |0.322          |
|29     |0.003     |0.001          |0.046     |0.014          |0.785     |0.324          |
|30     |0.002     |0.001          |0.040     |0.014          |0.784     |0.320          |

### Averages

|Vector size|2^20    |2^24    |2^29    |
|-----------|--------|--------|--------|
|Average execution time for C|0.002833 s|0.045633 s|0.805833 s|
|Average execution time for x86-64|0.000967 s|0.015633 s|0.324467 s|

### Analysis

The x86-64 kernel was significantly faster than the C kernel. For a vector size of 2^20, the x86-64 kernel had an average time of 0.000967 s, which is 65.9% faster than the C kernel's average time of 0.002833 s. Next, for a vector size of 2^24, the x86-64 kernel had an average time of 0.015633 s, which is 65.7% faster than the C kernel's average time of 0.045633 s. Lastly, for a vector size of 2^29, the x86-64 kernel had an average time of 0.324467 s, which is 59.5% faster than the C kernel's average time of 0.805833 s.

The reason why x86-64 is faster is likely because C is a higher-level programming language than x86-64 assembly. C includes abstractions that make it easier for the programmer. For example, in C, we don't have to keep moving data from memory to registers when we want to perform operations on them because C does that for us. However, these abstractions come at the cost of a slightly slower execution time due to overhead, and they also limit the ways in which we can perform operations. On the other hand, x86-64 is able to work more closely with the computer's hardware. In x86-64, we can work with registers in ways that cannot be replicated in higher-level programming languages like C, and this can lead to faster execution time.

## Screenshot of Program Output

<img width="1381" height="469" alt="Screenshot of Program" src="https://github.com/user-attachments/assets/f9c870cc-4d46-4ce9-9bfe-0d661a3029cf" />

This screenshot shows the outputs of the C kernel and the x86-64 kernel on the different vector sizes (small is 2^20, medium is 2^24, and large is 2^29), along with their execution times. The screenshot also shows the result of the correctness check. Because the program determined that the vectors outputted by the C kernel have exactly the same elements as the vectors outputted by the x86 kernel, it printed "The x86-64 kernel output is correct" for all three sizes of vectors.

## Video

Here is a link to a video showing the source code, compilation, and execution of the project.

https://youtu.be/IUiCfYc-pNg
