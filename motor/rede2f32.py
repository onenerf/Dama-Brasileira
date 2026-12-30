# Converte motor/rede.bin (inteiros) de volta para os pesos do treinador (KB=4 OK=4 PAT=4): rede2f32.py rede.bin saida.f32
import sys, numpy as np
b = open(sys.argv[1], 'rb').read(); NH = 128; magic, nh, np_ = np.frombuffer(b, '<u4', 3); p = 12
def rd(t, n):
    global p; a = np.frombuffer(b, t, n, p); p += a.nbytes; return a.astype('f4')
ft = rd('<i2', 4*144*NH).reshape(576, NH)/256; fb = rd('<i2', NH)/256; l1 = rd('i1', 32*8*2*NH)/256; b1 = rd('<i4', 256)/65536; l2 = rd('<i2', 256)/256; b2 = rd('<i4', 32)/65536
ids = np.frombuffer(b, '<u4', np_, p); p += 4*np_; pw = rd('i1', np_*NH).reshape(-1, NH)/128
pat = np.zeros((9*6561, NH), 'f4'); t = ids//6561; assert t.max() < 15; pat[(t//6*3 + t%3)*6561 + ids%6561] = pw; assert np.isin(t%6, [0, 1, 2]).all()
np.concatenate([x.ravel() for x in (ft, pat, fb, l1, b1, l2, b2)]).astype('<f4').tofile(sys.argv[2]); print(np_, 'desenhos')
