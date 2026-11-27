
class A:
    def speak(self): print("A")
class B(A):
    def speak(self): print("B"); super().speak()
class C(A):
    def speak(self): print("C"); super().speak()
class D(B, C):
    def speak(self): print("D"); super().speak()
    
d_obj = D()
d_obj.speak()
# Output:
# D
# B
# C
# A
# Notice: 'A' is only called ONCE because of Python's C3 Linearization.