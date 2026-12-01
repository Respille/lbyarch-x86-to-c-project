# x86-to-C Interface Programming Project
<b>By Christian Gendrano, S30B</b>

For this project, I coded the SAXPY operation in both C and x86-64 assembly, and I compared their execution times on vectors of various sizes.

## Comparison of Execution Times

### Raw Data

|Run #  |C (n=2^20)|x86-64 (n=2^20)|C (n=2^24)|x86-64 (n=2^24)|C (n=2^30)|x86-64 (n=2^30)|
|-------|----------|---------------|----------|---------------|----------|---------------|
|1      |0.010     |0.001          |0.120     |0.014          |7.323     |0.928          |
|2      |0.006     |0.001          |0.082     |0.010          |6.360     |4.263          |
|3      |0.003     |0.000          |0.036     |0.010          |2.544     |1.267          |
|4      |0.002     |0.000          |0.036     |0.012          |3.081     |1.484          |
|5      |0.007     |0.001          |0.170     |0.015          |7.204     |1.323          |
|6      |0.005     |0.000          |0.077     |0.015          |5.302     |1.227          |
|7      |0.003     |0.000          |0.038     |0.020          |2.466     |1.273          |
|8      |0.003     |0.000          |0.038     |0.010          |2.463     |1.266          |
|9      |0.010     |0.001          |0.167     |0.014          |7.859     |1.266          |
|10     |0.004     |0.000          |0.059     |0.012          |6.459     |2.834          |
|11     |0.002     |0.000          |0.038     |0.019          |2.475     |1.269          |
|12     |0.003     |0.000          |0.036     |0.009          |2.466     |1.266          |
|13     |0.003     |0.000          |0.037     |0.011          |2.436     |1.279          |
|14     |0.003     |0.000          |0.039     |0.010          |2.841     |0.682          |
|15     |0.009     |0.001          |0.126     |0.012          |6.536     |2.479          |
|16     |0.002     |0.000          |0.035     |0.010          |2.454     |1.280          |
|17     |0.003     |0.000          |0.039     |0.011          |2.467     |1.270          |
|18     |0.002     |0.001          |0.037     |0.012          |2.630     |1.268          |
|19     |0.002     |0.001          |0.038     |0.010          |2.469     |1.263          |
|20     |0.003     |0.000          |0.036     |0.010          |2.459     |1.279          |
|21     |0.003     |0.001          |0.037     |0.011          |2.475     |1.270          |
|22     |0.002     |0.001          |0.037     |0.009          |2.469     |1.263          |
|23     |0.002     |0.000          |0.035     |0.010          |2.426     |1.276          |
|24     |0.008     |0.000          |0.134     |0.017          |6.408     |2.388          |
|25     |0.002     |0.001          |0.035     |0.010          |2.553     |1.268          |
|26     |0.002     |0.001          |0.037     |0.012          |2.476     |1.277          |
|27     |0.002     |0.000          |0.039     |0.011          |2.468     |1.263          |
|28     |0.005     |0.000          |0.098     |0.017          |2.821     |1.277          |
|29     |0.002     |0.001          |0.036     |0.012          |2.458     |1.268          |
|30     |0.003     |0.000          |0.037     |0.011          |2.474     |1.264          |

### Averages

|Vector size|2^20    |2^24    |2^30    |
|-----------|--------|--------|--------|
|Average execution time for C|0.003867 s|0.060300 s|3.644067 s|
|Average execution time for x86-64|0.000400 s|0.012200 s|1.476000 s|

### Analysis

The x86-64 kernel was significantly faster than the C kernel. For a vector size of 2^20, the x86-64 kernel had an average time of 0.000400 s, which is 89.7% faster than the C kernel's average time of 0.003867 s. Next, for a vector size of 2^24, the x86-64 kernel had an average time of 0.012200 s, which is 79.8% faster than the C kernel's average time of 0.060300 s. Lastly, for a vetor size of 2^30, the x86-64 kernel had an average time of 1.476000 s, which is 59.5% faster than the C kernel's average time of 3.644067 s.

The reason why x86-64 is faster is likely because C is a higher-level programming language than x86-64 assembly. C includes abstractions that make it easier for the programmer. For example, in C, we don't have to keep moving data from memory to registers when we want to perform operations on them because C does that for us. However, these abstractions come at the cost of a slightly slower execution time due to overhead. On the other hand, x86-64 is able to work more closely with the computer's hardware. In x86-64, we can work with registers in ways that cannot be replicated in higher-level programming languages like C, and this can lead to faster execution time.

## Screenshot of Program Output

<img width="1413" height="417" alt="Screenshot of Program" src="https://github.com/user-attachments/assets/cd552591-ee45-47f9-8a42-7b3127ed7fa3" />

This screenshot shows the outputs of the C kernel and the x86-64 kernel on the different vector sizes (small is 2^20, medium is 2^24, and large is 2^30), along with their execution times.
