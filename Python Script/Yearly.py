import numpy as np
import matplotlib.pyplot as plt

def calcular_ahorro_exponencial(dias, A, k):
    ahorro_dias = []
    for x in range(1, dias + 1):
        monto_ahorro = A * (1 - np.exp(-k * x))
        monto_redondeado = round(monto_ahorro / 10) * 10
        ahorro_dias.append(monto_redondeado)
    return ahorro_dias

def calcular_ahorro_cuadratica(dias, a, b, c):
    ahorro_dias = []
    for x in range(1, dias + 1):
        monto_ahorro = a * x**2 + b * x + c
        monto_redondeado = round(monto_ahorro / 10) * 10
        ahorro_dias.append(monto_redondeado)
    return ahorro_dias

# Parámetros
dias = 365
A_exp = 2000  # Valor máximo de ahorro en pesos (para exponencial)
k_exp = 0.01  # Constante para ajustar la curva exponencial
a_quad = 0.02
b_quad = -2
c_quad = 110  # Constantes para ajustar la curva cuadrática

# Calcular los valores de ahorro
ahorro_dias_exponencial = calcular_ahorro_exponencial(dias, A_exp, k_exp)
ahorro_dias_cuadratica = calcular_ahorro_cuadratica(dias, a_quad, b_quad, c_quad)

# Imprimir los valores de dinero de cada día
print("Ahorro con función exponencial:")
for dia, monto in enumerate(ahorro_dias_exponencial, start=1):
    print(f"Día {dia}: Ahorra {monto} pesos")

print("\nAhorro con función cuadrática:")
for dia, monto in enumerate(ahorro_dias_cuadratica, start=1):
    print(f"Día {dia}: Ahorra {monto} pesos")

print("\n Suma Fun exp")
print(np.sum(ahorro_dias_exponencial))
print("-",np.sum(ahorro_dias_exponencial)/300)
print("\n Suma cuadratica")
print(np.sum(ahorro_dias_cuadratica))
print("-",np.sum(ahorro_dias_cuadratica)/300)


# Graficar la distribución de los valores de ahorro como puntos
#plt.plot(range(1, dias + 1), ahorro_dias_exponencial, label='Exponencial Inversa')
plt.plot(range(1, dias + 1), ahorro_dias_cuadratica, 'r',label='Objective: 231970$',linewidth = 4,)
plt.xlabel('Día')
plt.ylabel('Monto de Ahorro (Pesos)')
plt.title('Comparación de Distribuciones de Valores de Ahorro')
plt.grid(True)
plt.legend()
plt.show()
