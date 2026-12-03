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

    public static Veiculo parseVeiculo(String s) {
        String[] c = s.split(",");
        return new Veiculo(Integer.parseInt(c[0]), c[1], c[2], Integer.parseInt(c[3]), c[4],
                c[5].split(";"), Integer.parseInt(c[6]), Double.parseDouble(c[7]), c[8], c[9],
                Double.parseDouble(c[10]), Double.parseDouble(c[11]), Double.parseDouble(c[12]),
                Boolean.parseBoolean(c[13]), Data.parseData(c[14]));
    }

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

    private static String umaCasa(double x) {
        long v = (long) (x * 10 + 0.5);
        return (v / 10) + "." + (v % 10);
    }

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

class Celula {
    public Veiculo elemento;
    public Celula prox;

    public Celula(Veiculo elemento) {
        this.elemento = elemento;
        this.prox = null;
    }
}

class Lista {
    private Celula primeiro;
    private Celula ultimo;

    /* Inicializa lista com no cabeca */
    public Lista() {
        primeiro = new Celula(null);
        ultimo = primeiro;
    }

    public void inserirFim(Veiculo v) {
        // inseri no fim pra manter a ordem de chegada dos elementos
        ultimo.prox = new Celula(v);
        ultimo = ultimo.prox;
    }

    public Veiculo pesquisar(String modelo) {
        for (Celula i = primeiro.prox; i != null; i = i.prox) {
            if (i.elemento.getModelo().equals(modelo)) {
                return i.elemento;
            }
        }
        return null;
    }
}

class HashIndireta {
    private Lista[] tab;
    private int tamTab;

    /* tabela hash de tamanho 31 com uma lista em cada posicao */
    public HashIndireta() {
        this.tamTab = 31;
        this.tab = new Lista[tamTab];
        for (int i = 0; i < tamTab; i++) {
            tab[i] = new Lista();
        }
    }

    /* Calcula hash */
    public int hash(String modelo) {
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) {
            soma += (int) modelo.charAt(i);
        }
        return soma % tamTab;
    }

    /* Insere o veiculo na lista da posicao calculada */
    public void inserir(Veiculo v) {
        int pos = hash(v.getModelo());
        tab[pos].inserirFim(v);
    }

    /* pesquisa o modelo e imprime a posicao e veiculo ou -1 */
    public void pesquisar(String modelo) {
        int pos = hash(modelo);
        Veiculo v = tab[pos].pesquisar(modelo);
        if (v != null) {
            System.out.println(pos + " " + v.format());
        } else {
            System.out.println("-1");
        }
    }
}

public class Q11 {
    static Veiculo buscar(Veiculo[] todos, int id) {
        for (int i = 0; i < todos.length; i++) {
            if (todos[i].getId() == id) {
                return todos[i];
            }
        }
        return null;
    }

    public static void main(String[] args) throws Exception {
        Veiculo[] todos = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner sc = new Scanner(System.in);
        HashIndireta h = new HashIndireta();

        int id = sc.nextInt();
        while (id != -1) {
            Veiculo v = buscar(todos, id);
            if (v != null) {
                h.inserir(v);
            }
            id = sc.nextInt();
        }

        sc.nextLine();
        String chave = sc.nextLine();
        while (!chave.equals("FIM")) {
            h.pesquisar(chave);
            chave = sc.nextLine();
        }
    }
}