import numpy as np
import matplotlib.pyplot as plt
from docx import Document
from docx.shared import Inches, Pt
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

def calcular_ahorro_cuadratica(dias, a, b, c):
    ahorro_dias = []
    for x in range(1, dias + 1):
        monto_ahorro = a * x**2 + b * x + c
        monto_redondeado = round(monto_ahorro / 10) * 10
        ahorro_dias.append(monto_redondeado)
    return ahorro_dias

# Parámetros
dias = 365
a_quad = 0.02
b_quad = -2
c_quad = 110  # Constantes para ajustar la curva cuadrática

# Calcular los valores de ahorro
ahorro_dias_cuadratica = calcular_ahorro_cuadratica(dias, a_quad, b_quad, c_quad)

# Dividir los datos en columnas de 75 valores
columnas = [ahorro_dias_cuadratica[i:i+75] for i in range(0, len(ahorro_dias_cuadratica), 75)]

# Crear un nuevo documento de Word
doc = Document()

# Agregar un título (opcional)
doc.add_heading('Datos Generados', level=1)

# Crear una tabla con el número adecuado de columnas
num_filas = max(len(col) for col in columnas)
tabla = doc.add_table(rows=num_filas + 1, cols=len(columnas))
tabla.style = 'Table Grid'

# Definir el ancho deseado para las columnas (en pulgadas)
anchos_columnas = [Inches(1.254) for _ in range(len(columnas))]

# Agregar los encabezados de la tabla y establecer el ancho de las columnas
for j in range(len(columnas)):
    tabla.cell(0, j).text = f'Columna {j+1}'
    for cell in tabla.columns[j].cells:
        cell.width = anchos_columnas[j]

# Establecer el alto de las filas
alto_fila = Pt(1)  # Ajusta esto al valor que desees en puntos
for row in tabla.rows:
    tr = row._tr
    trPr = tr.get_or_add_trPr()
    trHeight = OxmlElement('w:trHeight')
    trHeight.set(qn('w:val'), str(alto_fila))
    trPr.append(trHeight)

# Agregar los datos a la tabla
for i in range(num_filas):
    for j in range(len(columnas)):
        if i < len(columnas[j]):
            tabla.cell(i + 1, j).text = str(columnas[j][i])
        else:
            tabla.cell(i + 1, j).text = ""

# Guardar el documento
doc.save('tabla_datos.docx')
