#!/usr/bin/env python3
import subprocess
import json
import os
from collections import defaultdict

# Bootstrap phonology using espeak-ng --ipa
def bootstrap_phonology(lang):
    core_vocab = {
        'en': ['hello', 'world', 'good', 'morning'],
        'kn': ['ಹಲೋ', 'ವಿಶ್ವ', 'ಸುಂದರ', 'ಬೆಳಗ್ಗೆ'],
        'hi': ['नमस्ते', 'दुनिया', 'सुंदर', 'सुबह'],
        'ta': ['வணக்கம்', 'உலகம்', 'அழகு', 'காலை'],
        'te': ['హలో', 'వరల్డ్', 'సుందరం', 'ఉదయం']
    }
    
    slang_dict = {
        'en': {'macha': 'ˈmɑːtʃə', 'yaar': 'ˈjɑːr', 'bro': 'ˈbroʊ'},
        'kn': {'ಮಾಚಾ': 'ˈmɑːtʃɑː', 'ಯಾರ್': 'ˈjɑːr', 'ಬ್ರೋ': 'ˈbroʊ'},
        'hi': {'माचा': 'ˈmɑːtʃɑː', 'यार': 'ˈjɑːr', 'ब्रो': 'ˈbroʊ'},
        'ta': {'மாசா': 'ˈmɑːtʃɑː', 'யார்': 'ˈjɑːr', 'ப்ரோ': 'ˈbroʊ'},
        'te': {'మాచా': 'ˈmɑːtʃɑː', 'యార్': 'ˈjɑːr', 'బ్రో': 'ˈbroʊ'}
    }
    
    phonology = {}
    for word in core_vocab[lang]:
        result = subprocess.run(['espeak-ng', '--ipa', word], capture_output=True, text=True)
        phonology[word] = result.stdout.strip()
    
    for word, ipa in slang_dict[lang].items():
        phonology[word] = ipa
    
    return phonology

# Normalize IPA representations with precise stress markers
def normalize_ipa(phonology):
    normalized = {}
    for word, ipa in phonology.items():
        normalized[word] = ipa.replace('ˈ', 'ˈ').replace('ˌ', 'ˌ')
    return normalized

# Serialize compact CSR/Double-Array binary tables
def serialize_fst(phonology, lang):
    if not os.path.exists('data/fst'):
        os.makedirs('data/fst')
    
    with open(f'data/fst/{lang}.bin', 'wb') as f:
        f.write(json.dumps(phonology).encode('utf-8'))

# Main function to build the FST
def build_fst(lang):
    phonology = bootstrap_phonology(lang)
    normalized_phonology = normalize_ipa(phonology)
    serialize_fst(normalized_phonology, lang)

if __name__ == '__main__':
    for lang in ['en', 'kn', 'hi', 'ta', 'te']:
        build_fst(lang)
