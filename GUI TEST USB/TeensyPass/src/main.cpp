#include <Audio.h>

// La Teensy est MASTER TDM : BCLK pin 21, FS pin 20, data out 7, data in 8.
#define Osc 0
#define OscTDM2Codec 0
#define OscCodec 0
#define Usb 1
#define SerialUSB 0


#if !Osc || OscTDM2Codec || OscCodec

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

#define USBIn 1
#define USBOut 1

#if USBIn
AudioInputUSBHex         usbIn;
#endif
#if USBOut
AudioOutputUSBHex        usbOut;           // Sortie audio de la teensy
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
AudioConnection c0(usbIn, 0, tdm_daisy_out,  0);
AudioConnection c1(usbIn, 1, tdm_daisy_out,  2);
AudioConnection c2(usbIn, 2, tdm_daisy_out,  4);
AudioConnection c3(usbIn, 3, tdm_daisy_out,  6);
AudioConnection c4(usbIn, 4, tdm_daisy_out,  8);
AudioConnection c5(usbIn, 5, tdm_daisy_out, 10);

AudioConnection p0(usbIn, 0, peaks[0], 0);
AudioConnection p1(usbIn, 1, peaks[1], 0);
AudioConnection p2(usbIn, 2, peaks[2], 0);
AudioConnection p3(usbIn, 3, peaks[3], 0);
AudioConnection p4(usbIn, 4, peaks[4], 0);
AudioConnection p5(usbIn, 5, peaks[5], 0);

AudioConnection mix0(tdm_daisy_in,  0, mixer_1a4 , 0);
AudioConnection mix1(tdm_daisy_in,  2, mixer_1a4 , 1);
AudioConnection mix2(tdm_daisy_in,  4, mixer_1a4 , 2);
AudioConnection mix3(tdm_daisy_in,  6, mixer_1a4 , 3);
AudioConnection mix4(tdm_daisy_in,  8, mixer_5et6, 0);
AudioConnection mix5(tdm_daisy_in, 10, mixer_5et6, 1);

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
AudioConnection pDaisy(master, 0, peak_daisy, 0);


#if USBOut
AudioConnection p_out1_usb(tdm_daisy_in, 0, usbOut, 0);
AudioConnection p_out2_usb(tdm_daisy_in, 2, usbOut, 1);
AudioConnection p_out3_usb(tdm_daisy_in, 4, usbOut, 2);
AudioConnection p_out4_usb(tdm_daisy_in, 6, usbOut, 3);
AudioConnection p_out5_usb(tdm_daisy_in, 8, usbOut, 4);
AudioConnection p_out6_usb(tdm_daisy_in, 10, usbOut, 5);
#endif

#if !Osc || OscTDM2Codec || OscCodec
AudioConnection c13(master, 0, tdm_codec_out, 12);
AudioConnection c14(master, 0, tdm_codec_out, 14);
#endif

const int reset_p = 34; 

void setup()
{
    pinMode(13, OUTPUT);
    AudioMemory(1500);   // TDM exige >= 16 blocs ; 50 = confortable
#if SerialUSB
    Serial.begin(115200);
#endif

#if !Osc || OscTDM2Codec || OscCodec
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

// Variables pour l'état des LEDs
bool is_sending = false;
bool is_receiving = false;
unsigned long last_peak_check = 0;

void loop()
{
    // On met à jour l'état du signal toutes les 50ms pour ne pas rater les pics
    if (millis() - last_peak_check > 50) {
        last_peak_check = millis();
        
        // Vérifie si on envoie du son à la Daisy
        bool sending_now = false;
        for (int i = 0; i < 6; i++) {
            if (peaks[i].available()) {
                if (peaks[i].read() > 0.001f) {
                    sending_now = true;
                }
            }
        }
        if (sending_now) is_sending = true; // On garde en mémoire pour un affichage stable
        else is_sending = false; // Remise à zéro si plus rien

        // Vérifie si on reçoit du son de la Daisy
        if (peak_daisy.available()) {
            if (peak_daisy.read() > 0.001f) {
                is_receiving = true;
            } else {
                is_receiving = false;
            }
        }
    }

    // Logique LED Teensy (Pin 13)
    if (is_sending && is_receiving) {
        digitalWrite(13, HIGH); // Allumé continu
    } else if (is_sending && !is_receiving) {
        // Clignotement
        digitalWrite(13, (millis() / 250) % 2 == 0 ? HIGH : LOW);
    } else {
        digitalWrite(13, LOW); // Éteint
    }

#if SerialUSB
    // Serial debug (optionnel)
#endif
}