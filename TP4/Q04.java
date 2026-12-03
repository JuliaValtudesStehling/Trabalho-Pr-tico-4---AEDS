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

    /* Converte string em objeto Data */
    public static Data parseData(String s) {
        String[] p = s.split("-");
        return new Data(Integer.parseInt(p[0]), Integer.parseInt(p[1]), Integer.parseInt(p[2]));
    }

    /* Formata a data como DD/MM/AAAA */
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

    /* Construtor do veiculo */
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

    /* Cria um Veiculo a partir de uma linha do csv */
    public static Veiculo parseVeiculo(String s) {
        String[] c = s.split(",");
        return new Veiculo(Integer.parseInt(c[0]), c[1], c[2], Integer.parseInt(c[3]), c[4],
                c[5].split(";"), Integer.parseInt(c[6]), Double.parseDouble(c[7]), c[8], c[9],
                Double.parseDouble(c[10]), Double.parseDouble(c[11]), Double.parseDouble(c[12]),
                Boolean.parseBoolean(c[13]), Data.parseData(c[14]));
    }

    /* Formata todos os campos no padrao pedido */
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

    /* Arredonda para 1 casa decimal */
    private static String umaCasa(double x) {
        long v = (long) (x * 10 + 0.5);
        return (v / 10) + "." + (v % 10);
    }

    /* Arredonda para 2 casas decimais */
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
    /* Le o arquivo csv e retorna o vetor de veiculos */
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

public class Q04 {
    /* Procura um veiculo pelo id */
    static Veiculo buscar(Veiculo[] todos, int id) {
        for (int i = 0; i < todos.length; i++) {
            if (todos[i].getId() == id) {
                return todos[i];
            }
        }
        return null;
    }

    /* Compara por co2 e desempata por transmissao */
    static int comparar(Veiculo a, Veiculo b) {
        if (a.getCo2() < b.getCo2()) {
            return -1;
        }
        if (a.getCo2() > b.getCo2()) {
            return 1;
        }
        return a.getTransmissao().compareTo(b.getTransmissao());
    }

    /* Sobe elemento no heap de tamanho tamHeap */
    static void construir(Veiculo[] heap, int tamHeap) {
        for (int i = tamHeap; i > 1 && comparar(heap[i], heap[i / 2]) > 0; i /= 2) {
            Veiculo tmp = heap[i];
            heap[i] = heap[i / 2];
            heap[i / 2] = tmp;
        }
    }

    /* Desce a raiz para manter o max-heap */
    static void reconstruir(Veiculo[] heap, int tamHeap) {
        int i = 1;
        while (i <= (tamHeap / 2)) {
            int filho = (2 * i == tamHeap || comparar(heap[2 * i], heap[2 * i + 1]) > 0) ? 2 * i : 2 * i + 1;
            if (comparar(heap[i], heap[filho]) < 0) {
                Veiculo tmp = heap[i];
                heap[i] = heap[filho];
                heap[filho] = tmp;
                i = filho;
            } else {
                i = tamHeap;
            }
        }
    }

    /* max-heap de tamanho k para manter apenas os k menores */
    static void heapsortParcial(Veiculo[] vet, int n, int k) {
        int tam = (k < n) ? k : n;
        if (tam <= 0) {
            return;
        }
        // usei max-heap de tamanho k porque o topo mostra o maior dos k menores selecionados
        Veiculo[] heap = new Veiculo[tam + 1];
        for (int i = 0; i < tam; i++) {
            heap[i + 1] = vet[i];
            construir(heap, i + 1);
        }
        for (int i = tam; i < n; i++) {
            if (comparar(vet[i], heap[1]) < 0) {
                heap[1] = vet[i];
                reconstruir(heap, tam);
            }
        }
        int tamHeap = tam;
        while (tamHeap > 1) {
            Veiculo tmp = heap[1];
            heap[1] = heap[tamHeap];
            heap[tamHeap] = tmp;
            tamHeap--;
            reconstruir(heap, tamHeap);
        }
        for (int i = 0; i < tam; i++) {
            vet[i] = heap[i + 1];
        }
    }

    /* Le os ids ate -1 e imprime os 10 menores por co2 */
    public static void main(String[] args) throws Exception {
        Veiculo[] todos = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner sc = new Scanner(System.in);

        Veiculo[] vet = new Veiculo[5000];
        int n = 0;
        int id = sc.nextInt();
        while (id != -1) {
            Veiculo v = buscar(todos, id);
            if (v != null) {
                vet[n++] = v;
            }
            id = sc.nextInt();
        }

        heapsortParcial(vet, n, 10);

        int lim = (10 < n) ? 10 : n;
        for (int i = 0; i < lim; i++) {
            System.out.println(vet[i].format());
        }
    }
}