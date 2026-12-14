fm radio reciever module using an esp32 and a tea5767 module

thanks to RalphBacon on the [guide](https://github.com/RalphBacon/TEA5767-FM-Radio-module) to using the tea5767 module

- uses I2C for communication between esp32 and tea5767 module
- displays which station is being played through ILI9225 display (SPI)
- change channels using potentiometer
- can listen via earphone jack output built into the tea5767 module
- in the future, add speaker circuitry so the final audio can be more clear with filters etc

Below are the updates that have been done for the module (moreso for my own recordkeeping):

- Update 4 (7/12)
  Station gets updated as required now, demo is [here](https://youtube.com/shorts/_YZnLCtBfWw?feature=share)

- Update 3 (4/12):
  ADC converts reading to a given radio station in the Australian FM band (station still hardcoded to 91.5)
  [video link](https://github.com/user-attachments/assets/f312e382-b6a1-412f-8c00-7a0202e6fb6d)

- Update 2 (3/12):
  Set up ADC reader for station tuning.
  
  <img width="688" height="917" alt="image" src="https://github.com/user-attachments/assets/32b24b76-ac3a-4891-9b99-e1ed5ff61ddd" />


- Update 1 (2/12): 
  Integrated ILI9225 display with the esp32.
  
  <img width="688" height="917" alt="image" src="https://github.com/user-attachments/assets/5315c40c-e970-4bfe-8353-0e303e3ba75e" />


- Initial (30/11):
  Hardcoded the radio station to 91.5 and outputs through an earphone (audio jack)
