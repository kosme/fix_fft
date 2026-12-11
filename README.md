# fix_fft
Fix_fft library

Repo for the fix_fft Fast Fourier Transform library.
The implemetantion of this library is not mine, this is how I found it online.
I will only update it so it can be used under current compiler standards.

## Usage
`fix_fft(fr, fi, m, inverse)` transforms, in place, two `int8_t` arrays (real and imaginary parts) of 2^m samples, with m <= 8 (256 samples at most). For a real signal, clear `fi` before each call and pass `inverse = 0`. The forward transform scales the result by 1/N, so a sine of amplitude A gives a magnitude of about A/2 in its bin.

See [examples/fix_fft_peak](examples/fix_fft_peak/fix_fft_peak.ino) for a sketch that finds the strongest frequency in a signal, either a built-in test sine or samples read from an analog pin.
