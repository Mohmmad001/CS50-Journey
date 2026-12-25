import fpdf

def main():
    name = input("Name: ")

    pdf = fpdf.FPDF(orientation="P", unit="mm", format="A4")
    pdf.add_page()
    pdf.set_font("helvetica", style="B", size=20)
    pdf.cell(0, 60, 'CS50 Shirtificate', align='C' , center=True)
    pdf.image("shirtificate.png", 0, 50, pdf.w)

    pdf.set_text_color(255, 255, 255)
    pdf.set_xy(0, 90)
    pdf.cell(0, 10, name, align='C')
    pdf.output("shirtificate.pdf")




main()
