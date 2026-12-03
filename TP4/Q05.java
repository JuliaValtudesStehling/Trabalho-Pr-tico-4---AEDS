import java.io.File;
import java.util.Scanner;

class Data {
    private int ano;
    private int mes;
    private int dia;

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    public int getAno() {
        return ano;
    }

    public int getMes() {
        return mes;
    }

    public int getDia() {
        return dia;
    }

    public static Data parseData(String s) {
        String[] p = s.split("-");
        return new Data(Integer.parseInt(p[0]), Integer.parseInt(p[1]), Integer.parseInt(p[2]));
    }

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
}

class Veiculo {
    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String[] combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumoCidade;
    private double consumoEstrada;
    private double co2;
    private boolean turbo;
    private Data dataRegistro;

    public Veiculo(int id, String marca, String modelo, int ano, String categoria,
                   String[] combustivel, int cilindros, double cilindrada,
                   String transmissao, String tracao, double consumoCidade,
                   double consumoEstrada, double co2, boolean turbo, Data dataRegistro) {
        this.id = id;
        this.marca = marca;
        this.modelo = modelo;
        this.ano = ano;
        this.categoria = categoria;
        this.combustivel = combustivel;
        this.cilindros = cilindros;
        this.cilindrada = cilindrada;
        this.transmissao = transmissao;
        this.tracao = tracao;
        this.consumoCidade = consumoCidade;
        this.consumoEstrada = consumoEstrada;
        this.co2 = co2;
        this.turbo = turbo;
        this.dataRegistro = dataRegistro;
    }

    public int getId() {
        return id;
    }

    public String getMarca() {
        return marca;
    }

    public String getModelo() {
        return modelo;
    }

    public int getAno() {
        return ano;
    }

    public String getCategoria() {
        return categoria;
    }

    public String[] getCombustivel() {
        return combustivel;
    }
    public int getCilindros() {
        return cilindros;
    }

    public double getCilindrada() {
        return cilindrada;
    }

    public String getTransmissao() {
        return transmissao;
    }

    public String getTracao() {
        return tracao;
    }

    public double getConsumoCidade() {
        return consumoCidade;
    }

    public double getConsumoEstrada() {
        return consumoEstrada;
    }

    public double getCo2() {
        return co2;
    }

    public boolean isTurbo() {
        return turbo;
    }

    public Data getDataRegistro() {
        return dataRegistro;
    }

    /* Faz o parse de uma linha do csv */
    public static Veiculo parseVeiculo(String s) {
        String[] c = s.split(",");
        return new Veiculo(Integer.parseInt(c[0]), c[1], c[2], Integer.parseInt(c[3]), c[4],
                c[5].split(";"), Integer.parseInt(c[6]), Double.parseDouble(c[7]), c[8], c[9],
                Double.parseDouble(c[10]), Double.parseDouble(c[11]), Double.parseDouble(c[12]),
                Boolean.parseBoolean(c[13]), Data.parseData(c[14]));
    }

    /* Formata a saida do veiculo */
    public String format() {
        String comb = "[";
        for (int i = 0; i < combustivel.length; i++) {
            comb = comb + combustivel[i];
            if (i < combustivel.length - 1) {
                comb = comb + ",";
            }
        }
        comb = comb + "]";
        return "[" + id + " ## " + marca + " ## " + modelo + " ## " + ano + " ## " + categoria
                + " ## " + comb + " ## " + cilindros + " ## " + umaCasa(cilindrada) + " ## " + transmissao
                + " ## " + tracao + " ## " + duasCasas(consumoCidade) + " ## " + duasCasas(consumoEstrada)
                + " ## " + umaCasa(co2) + " ## " + turbo + " ## " + dataRegistro.format() + "]";
    }

    /* Formata com 1 casa decimal */
    private static String umaCasa(double x) {
        long v = (long) (x * 10 + 0.5);
        return (v / 10) + "." + (v % 10);
    }

    /* Formata com 2 casas decimais */
    private static String duasCasas(double x) {
        long v = (long) (x * 100 + 0.5);
        long cent = v % 100;
        String zero = "";
        if (cent < 10) {
            zero = "0";
        }
        return (v / 100) + "." + zero + cent;
    }
}

class LeitorCsv {
    /* le o arquivo csv e devolve os veiculos */
    public static Veiculo[] ler(String caminhoArquivo) throws Exception {
        Scanner sc = new Scanner(new File(caminhoArquivo));
        sc.nextLine();
        int n = 0;
        while (sc.hasNextLine()) {
            if (sc.nextLine().length() > 0) {
                n++;
            }
        }
        sc.close();

        Veiculo[] veiculos = new Veiculo[n];
        sc = new Scanner(new File(caminhoArquivo));
        sc.nextLine();
        int i = 0;
        while (sc.hasNextLine()) {
            String linha = sc.nextLine();
            if (linha.length() > 0) {
                veiculos[i] = Veiculo.parseVeiculo(linha);
                i++;
            }
        }
        sc.close();
        return veiculos;
    }
}

class No {
    public Veiculo elemento;
    public No esq;
    public No dir;

    public No(Veiculo elemento) {
        this.elemento = elemento;
        this.esq = null;
        this.dir = null;
    }
}

class ArvoreBinaria {
    private No raiz;

    public ArvoreBinaria() {
        raiz = null;
    }

    /* Insere veiculo na arvore */
    public void inserir(Veiculo v) {
        raiz = inserir(v, raiz);
    }

    /* Insere ordenando pelo campo modelo */
    private No inserir(Veiculo v, No atual) {
        if (atual == null) {
            atual = new No(v);
        } else if (v.getModelo().compareTo(atual.elemento.getModelo()) < 0) {
            atual.esq = inserir(v, atual.esq);
        } else if (v.getModelo().compareTo(atual.elemento.getModelo()) > 0) {
            atual.dir = inserir(v, atual.dir);
        }
        return atual;
    }

    /* imprime o caminho da busca e se encontrou */
    public void pesquisar(String modelo) {
        System.out.print("raiz ");
        boolean achou = pesquisar(modelo, raiz);
        System.out.println(achou ? "SIM" : "NAO");
    }

    /* busca recursiva imprimindo esq/dir */
    private boolean pesquisar(String modelo, No atual) {
        boolean resp;
        if (atual == null) {
            resp = false;
        } else if (modelo.equals(atual.elemento.getModelo())) {
            resp = true;
        } else if (modelo.compareTo(atual.elemento.getModelo()) < 0) {
            System.out.print("esq ");
            resp = pesquisar(modelo, atual.esq);
        } else {
            System.out.print("dir ");
            resp = pesquisar(modelo, atual.dir);
        }
        return resp;
    }

    /* Percorre em ordem */
    public void caminharCentral() {
        caminharCentral(raiz);
    }

    /* Imprime os nos em ordem crescente de modelo */
    private void caminharCentral(No atual) {
        if (atual != null) {
            caminharCentral(atual.esq);
            System.out.println(atual.elemento.format());
            caminharCentral(atual.dir);
        }
    }
}

public class Q05 {
    /* Busca veiculo pelo id */
    static Veiculo buscar(Veiculo[] todos, int id) {
        for (int i = 0; i < todos.length; i++) {
            if (todos[i].getId() == id) {
                return todos[i];
            }
        }
        return null;
    }

    /*Insercao, pesquisa e caminhamento */
    public static void main(String[] args) throws Exception {
        Veiculo[] todos = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner sc = new Scanner(System.in);
        ArvoreBinaria arv = new ArvoreBinaria();

        int id = sc.nextInt();
        while (id != -1) {
            Veiculo v = buscar(todos, id);
            if (v != null) {
                arv.inserir(v);
            }
            id = sc.nextInt();
        }

        // tive que dar um nextLine antes pra consumir a quebra depois do -1
        sc.nextLine();
        String chave = sc.nextLine();
        while (!chave.equals("FIM")) {
            arv.pesquisar(chave);
            chave = sc.nextLine();
        }

        arv.caminharCentral();
    }
}