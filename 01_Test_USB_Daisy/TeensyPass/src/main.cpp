/**
 * @file main.cpp
 * @brief Point d'entrée pour la carte Teensy fonctionnant comme passerelle audio (TeensyPass).
 *
 * Ce firmware configure la Teensy comme maître TDM. Elle fait l'interface
 * entre le codec CS42448 (entrée/sortie analogique), la connexion USB (vers le PC),
 * et la carte Daisy Seed (DSP) via le bus TDM2.
 * Elle achemine les 6 cordes depuis l'entrée vers la Daisy, puis récupère 
 * le signal traité pour l'envoyer vers la sortie analogique et/ou USB.
 */

#include <Audio.h>

// La Teensy est MASTER TDM : BCLK pin 21, FS pin 20, data out 7, data in 8.

// --- Source audio d'entrée (choisir UN seul mode à 1, les autres à 0) ---
// Osc : Genere une oscillation et l'envoie sur le canal TDM2 (sans le recevoir)
#define Osc 0
// OscTDM2Codec : Genere une oscillation, l'envoie sur le canal TDM2, le recoit, 
// et le renvoie au canal TDM1
#define OscTDM2Codec 0
// OscCodec : Genere uns oscillation et l'envoie directement au canal TDM1
#define OscCodec 0
#define DirectCodec 1
// Si tous les modes ci-dessus sont à 0 :
//   - Mode normal : l'entrée audio vient du codec CS42448 (micro/instrument),
//     est envoyée à la Daisy via TDM2, puis le retour Daisy est mixé et
//     renvoyé vers le codec.
//   - Mode USB : L'entrée audio vient du canal USB (a configurer si dessous)

// --- Sortie USB ---
// Usb : Active le support audio USB (entrée et/ou sortie).
// /!\ Il faut ensuite configurer USBIn et USBOut
#define Usb 1

// --- Debug série ---
// SerialUSB : Active  la communication Serial pour avoir des Logs etc...
#define SerialUSB 1

#if !Osc || OscTDM2Codec || OscCodec || DirectCodec

DMAMEM AudioControlCS42448 cs42448_1;      // Contrôleur matériel CsS42448dd

AudioInputTDM       tdm_codec_in;
AudioOutputTDM       tdm_codec_out;
#endif
#if Osc || OscTDM2Codec || OscCodec
AudioSynthWaveform osc[6];
#endif

AudioOutputTDM2     tdm_daisy_out;       // 16 ports -> 8 slots de 32 bits
AudioInputTDM2      tdm_daisy_in;
AudioAnalyzePeak    peak_daisy;    // ce que la Daisy nous renvoie
AudioAnalyzePeak    peaks[6];      

#if Usb

// USBIn : Mettre a 1 si l'on souhaite envoyer un signal depuis USB
#define USBIn 0
// USBOut : Mettre a 1 si l'on souhaite recevoir le signal depuis USB
#define USBOut 1

#if USBIn
AudioInputUSB            usbIn;
#endif
#if USBOut
AudioOutputUSB           usbOut;           // Sortie audio de la teensy
#endif
#endif

AudioMixer4              mixer_1a4;   
AudioMixer4              mixer_5et6;  
AudioMixer4              master;      


#pragma region Test OSC

// 6 canaux hexa vers la Daisy : ports PAIRS 0..10 = slots 0..5
#if Osc
AudioConnection c0(osc[0], 0, tdm_daisy_out,  0);
AudioConnection c1(osc[1], 0, tdm_daisy_out,  2);
AudioConnection c2(osc[2], 0, tdm_daisy_out,  4);
AudioConnection c3(osc[3], 0, tdm_daisy_out,  6);
AudioConnection c4(osc[4], 0, tdm_daisy_out,  8);
AudioConnection c5(osc[5], 0, tdm_daisy_out, 10);
#elif OscTDM2Codec
AudioConnection c0(osc[0], 0, tdm_daisy_out,  0);
AudioConnection c1(osc[1], 0, tdm_daisy_out,  2);
AudioConnection c2(osc[2], 0, tdm_daisy_out,  4);
AudioConnection c3(osc[3], 0, tdm_daisy_out,  6);
AudioConnection c4(osc[4], 0, tdm_daisy_out,  8);
AudioConnection c5(osc[5], 0, tdm_daisy_out, 10);

AudioConnection mix0(tdm_daisy_in,  0, mixer_1a4 , 0);
AudioConnection mix1(tdm_daisy_in,  2, mixer_1a4 , 1);
AudioConnection mix2(tdm_daisy_in,  4, mixer_1a4 , 2);
AudioConnection mix3(tdm_daisy_in,  6, mixer_1a4 , 3);
AudioConnection mix4(tdm_daisy_in,  8, mixer_5et6, 0);
AudioConnection mix5(tdm_daisy_in, 10, mixer_5et6, 1);
#elif OscCodec
AudioConnection c0(osc[0], 0, mixer_1a4,  0);
AudioConnection c1(osc[1], 0, mixer_1a4,  1);
AudioConnection c2(osc[2], 0, mixer_1a4,  2);
AudioConnection c3(osc[3], 0, mixer_1a4,  3);
AudioConnection c4(osc[4], 0, mixer_5et6, 0);
AudioConnection c5(osc[5], 0, mixer_5et6, 1);

#pragma endregion

#elif USBIn
// Entrée depuis Reaper toujours en Hexa (6 canaux séparés)
AudioConnection c0(usbIn, 0, tdm_daisy_out,  0);
AudioConnection c1(usbIn, 1, tdm_daisy_out,  2);
AudioConnection c2(usbIn, 2, tdm_daisy_out,  4);
AudioConnection c3(usbIn, 3, tdm_daisy_out,  6);
AudioConnection c4(usbIn, 4, tdm_daisy_out,  8);
AudioConnection c5(usbIn, 5, tdm_daisy_out, 10);

AudioConnection mix0(tdm_daisy_in,  0, mixer_1a4 , 0);
AudioConnection mix1(tdm_daisy_in,  2, mixer_1a4 , 1);
AudioConnection mix2(tdm_daisy_in,  4, mixer_1a4 , 2);
AudioConnection mix3(tdm_daisy_in,  6, mixer_1a4 , 3);
AudioConnection mix4(tdm_daisy_in,  8, mixer_5et6, 0);
AudioConnection mix5(tdm_daisy_in, 10, mixer_5et6, 1);

#elif DirectCodec

AudioConnection c0(tdm_codec_in, 10, mixer_1a4,  0);
AudioConnection c1(tdm_codec_in,  8, mixer_1a4,  1);
AudioConnection c2(tdm_codec_in,  6, mixer_1a4,  2);
AudioConnection c3(tdm_codec_in,  4, mixer_1a4,  3);
AudioConnection c4(tdm_codec_in,  2, mixer_5et6, 0);
AudioConnection c5(tdm_codec_in,  0, mixer_5et6, 1);

#else 
AudioConnection c0(tdm_codec_in, 10, tdm_daisy_out,  0);
AudioConnection c1(tdm_codec_in,  8, tdm_daisy_out,  2);
AudioConnection c2(tdm_codec_in,  6, tdm_daisy_out,  4);
AudioConnection c3(tdm_codec_in,  4, tdm_daisy_out,  6);
AudioConnection c4(tdm_codec_in,  2, tdm_daisy_out,  8);
AudioConnection c5(tdm_codec_in,  0, tdm_daisy_out, 10);


AudioConnection mix0(tdm_daisy_in,  0, mixer_1a4 , 0);
AudioConnection mix1(tdm_daisy_in,  2, mixer_1a4 , 1);
AudioConnection mix2(tdm_daisy_in,  4, mixer_1a4 , 2);
AudioConnection mix3(tdm_daisy_in,  6, mixer_1a4 , 3);
AudioConnection mix4(tdm_daisy_in,  8, mixer_5et6, 0);
AudioConnection mix5(tdm_daisy_in, 10, mixer_5et6, 1);
#endif


AudioConnection mast1(mixer_1a4, 0, master, 0);
AudioConnection mast2(mixer_5et6, 0, master, 1);


#if USBOut
#if USBStereo
AudioConnection p_outL_usb(master, 0, usbOut, 0);
AudioConnection p_outR_usb(master, 0, usbOut, 1);
#elif USBHexa
AudioConnection p_out0_usb(tdm_daisy_in, 0, usbOut, 0);
AudioConnection p_out1_usb(tdm_daisy_in, 2, usbOut, 1);
AudioConnection p_out2_usb(tdm_daisy_in, 4, usbOut, 2);
AudioConnection p_out3_usb(tdm_daisy_in, 6, usbOut, 3);
AudioConnection p_out4_usb(tdm_daisy_in, 8, usbOut, 4);
AudioConnection p_out5_usb(tdm_daisy_in, 10, usbOut, 5);
#endif
#endif


#if !Osc || OscTDM2Codec || OscCodec  || DirectCodec
AudioConnection c13(master, 0, tdm_codec_out, 12);
AudioConnection c14(master, 0, tdm_codec_out, 14);
#endif


// /!\ - Pin 2 sur la carte prototype de base 
//     - Pour communication avec le TDM2 et le Codec, le reset du Codec, etant relié a une pin
//       du TDM2 sur le prototype, il faut allors sectionner la piste, souder un cable, et brancher 
//       sur une piste non utilisé. Ici, nous utilisons la pin 34 qui etait utilisée pour la 
//       communication avec l'ecran du prototype, mais cela reste changeable.
const int reset_p = 2; 

// ================================================================
/**
 * @brief Point d'entrée principal.
 * 
 * Initialise le codec audio matériel, configure les paramètres TDM,
 * alloue la mémoire pour les buffers audio (AudioMemory) et lance
 * les oscillateurs de test si activés.
 */
void setup() {
    AudioMemory(1500);   // TDM exige >= 16 blocs ; 50 = confortable
  
#if SerialUSB
  Serial.begin(115200);
#endif

#if !Osc || OscTDM2Codec || OscCodec  || DirectCodec
    pinMode(reset_p, OUTPUT);                                    
    //Power-Up Sequence
    digitalWrite(reset_p, LOW);
    delay(800);
    digitalWrite(reset_p, HIGH);
    delay(10);

    if (cs42448_1.enable()) {
        #if SerialUSB
        Serial.println("configured CS42448");
    } else {
        Serial.println("failed to config CS42448");
        #endif
    }
    
    cs42448_1.inputLevel(1);
    cs42448_1.volume(1.0);
#endif

#if Osc || OscTDM2Codec || OscCodec
    for(int i = 0; i < 6; i++)
        osc[i].begin(0.5f, 440.0f, WAVEFORM_SINE); // 110..660 Hz
#endif

#if !SerialUSB
    Serial.end();
#endif
}

void loop()
{

#if SerialUSB
    if (peaks[0].available()) {
        Serial.print("Niveaux des cordes (peak): ");
        for (int i = 0; i < 6; i++) {
            Serial.print("C");
            Serial.print(i + 1);
            Serial.print(": ");
            // read() consomme la valeur et la retourne.
            Serial.print(peaks[i].read(), 3); 
            if (i < 5) {
                Serial.print(" | ");
            }
        }
        Serial.println();
    }

    // Serial.println("Loop effectué");
    
    if(peak_daisy.available())
    {
        // Attendu : ~0.2 (amplitude du test tone 440 Hz généré par la Daisy)
        Serial.print("Retour Daisy slot 6, peak = ");
        Serial.println(peak_daisy.read(), 3);
    }
#endif

    //delay(500);
}