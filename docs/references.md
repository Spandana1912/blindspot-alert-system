# References

## Research papers

1. Y. Mo, R. Vijay, R. Rufus, N. de Boer, J. Kim and M. Yu, "Enhanced Perception for Autonomous Vehicles at Obstructed Intersections: An Implementation of Vehicle to Infrastructure (V2I) Collaboration," *Sensors*, vol. 24, no. 3, art. 936, 2024. https://doi.org/10.3390/s24030936
   - **Used for:** roadside sensing at blocked intersections; communication delay and packet delivery as measures.
2. Y. Huang, Y. Wang, X. Yan, X. Li, K. Duan and Q. Xue, "Using a V2V- and V2I-based collision warning system to improve vehicle interaction at unsignalized intersections," *Journal of Safety Research*, vol. 83, pp. 282–293, 2022. https://doi.org/10.1016/j.jsr.2022.09.002
   - **Used for:** evidence that collision warnings help drivers at intersections without signals.
3. D. Sahu, S. Prakash, V. K. Pandey, P. Dixit, T. Yang, R. S. Rathore, L. Wang, Y. Alkhrijah and K. Cengiz, "Edge based distributed framework for real time hazard detection and road safety in smart transportation," *Scientific Reports*, art. 12232, 2026. https://doi.org/10.1038/s41598-026-42899-w
   - **Used for:** the reason for processing at the edge instead of in a central server.

## Standards and guidelines

4. Indian Roads Congress, *IRC:66-1976, Recommended Practice for Sight Distance on Rural Highways*, New Delhi, 1976. https://law.resource.org/pub/in/bis/irc/irc.gov.in.066.1976.pdf
   - **Used for:** the 2.5 s reaction time and the stopping distance formula behind the warning time.
5. Indian Roads Congress, *IRC:52-2019*. https://law.resource.org/pub/in/bis/irc/irc.gov.in.052.2019.pdf
   - **Used for:** background on hill roads.
6. *AIS-162, Advanced Emergency Braking Systems (AEBS)*, Automotive Industry Standard, Government of India. https://icat.in/wp-content/uploads/2026/05/4_AIS-162_F_ede64967-5380-4e2e-b284-446ad13fc308.pdf
   - **Used for:** background on collision avoidance rules in India.
7. NPTEL, "Sight distance," *Geometric Design of Highways*, Lecture 13. https://archive.nptel.ac.in/content/storage2/courses/105101087/13-Ltexhtml/p4/p.html
   - **Used for:** explanation of stopping sight distance and friction values.

## News articles and statistics

8. *The New Indian Express*, report on the defective safety system on Valparai Ghat Road, 7 October 2024. https://www.newindianexpress.com/states/tamil-nadu/2024/Oct/07/safety-system-defective-on-valparai-ghat-road
9. *The New Indian Express*, report on a fatal accident at a blind turn in Madhya Pradesh, 20 May 2017. https://www.newindianexpress.com/india/2017/May/20/trio-of-childhood-friends-crushed-to-death-by-suv-in-madhya-pradesh-1607022.html
10. *DT Next*, report on a tourist van overturning on the Coonoor road. https://www.dtnext.in/news/tamilnadu/11-injured-as-tourist-van-passing-through-coonoor-road-overturns-797140
11. Federal Highway Administration, "About Intersection Safety," U.S. Department of Transportation. https://highways.fhwa.dot.gov/safety/intersection-safety/about

## Technical documentation

12. Espressif Systems, "ESP-NOW," *ESP-IDF Programming Guide*. https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html
    - **Used for:** wireless communication between the boards.
13. Robocraze, "HC-SR04 Ultrasonic Distance Sensor Module," product page. https://robocraze.com/products/ultrasonic-sensor-hc-sr04
    - **Used for:** the 5 V output of the sensor, which is why the divider is needed.

## Warning time calculation (from reference 4)

Stopping distance = 0.278 × V × t + V² / (254 × f), with t = 2.5 s. Warning time = stopping distance ÷ speed. For V = 40 km/h (11.1 m/s):

| Road | Friction f | Reaction | Braking | Total distance | Warning time |
|---|---|---|---|---|---|
| Dry | 0.38 | 27.8 m | 16.6 m | 44.4 m | **4.0 s** |
| Wet | 0.25 (our assumption) | 27.8 m | 25.2 m | 53.0 m | **4.8 s** (4.7 s used in the code) |
