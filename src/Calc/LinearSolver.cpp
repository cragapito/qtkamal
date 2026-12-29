#include "LinearSolver.h"

#include <cmath>
#include <stdexcept>

// TODO: Calcular área de incerteza
LinearSolver::LinearSolver(const vector<Straight *> &v)
    : m(nullptr), b(nullptr), m_res(nullptr), res(nullptr), sto(0) {

  vector<Straight *> valid;
  valid.reserve(v.size());
  for (size_t i = 0; i < v.size(); i++) {
    if (v.at(i) != nullptr && v.at(i)->isValid()) {
      valid.push_back(v.at(i));
    }
  }

  // Dados insuficientes após filtrar retas nulas ou degeneradas/inválidas
  if (valid.size() < 2) {
    throw invalid_argument(
        "LinearSolver: são necessárias ao menos 2 retas válidas.");
  }

  sto = static_cast<unsigned int>(valid.size());
  m = gsl_matrix_alloc(sto, 2); // Matriz de incógnitas
  b = gsl_vector_alloc(sto);    // Matriz de independentes

  for (unsigned int i = 0; i < sto; i++) {
    gsl_matrix_set(m, i, 0, valid.at(i)->a);
    gsl_matrix_set(m, i, 1, valid.at(i)->b);
    gsl_vector_set(b, i, -valid.at(i)->c);
  }
}

Point *LinearSolver::solve() {

  // Dados insuficientes
  if (sto < 2 || !m || !b) {
    throw invalid_argument("LinearSolver: dados insuficientes.");
  }

  // Verifica se todas as retas válidas são paralelas/colineares (invariante à escala)
  double a0 = gsl_matrix_get(m, 0, 0);
  double b0 = gsl_matrix_get(m, 0, 1);
  double n0 = std::hypot(a0, b0);
  double u0 = a0 / n0;
  double v0 = b0 / n0;
  double max_sin = 0.0;
  for (unsigned int i = 1; i < sto; i++) {
    double ai = gsl_matrix_get(m, i, 0);
    double bi = gsl_matrix_get(m, i, 1);
    double ni = std::hypot(ai, bi);
    double sin_theta = std::fabs(u0 * (bi / ni) - v0 * (ai / ni));
    if (sin_theta > max_sin) {
      max_sin = sin_theta;
    }
  }
  if (max_sin <= 1e-9) {
    throw invalid_argument(
        "LinearSolver: retas paralelas ou colineares não possuem interseção única.");
  }

  gsl_vector *m_tau = gsl_vector_alloc(2);
  gsl_vector *m_x = gsl_vector_alloc(2);
  if (m_res) {
    gsl_vector_free(m_res);
    m_res = nullptr;
  }
  m_res = gsl_vector_alloc(sto);

  gsl_linalg_QR_decomp(m, m_tau);

  double r00 = std::fabs(gsl_matrix_get(m, 0, 0));
  double r11 = std::fabs(gsl_matrix_get(m, 1, 1));
  if (!std::isfinite(r00) || !std::isfinite(r11) || r00 == 0.0 || r11 == 0.0) {
    gsl_vector_free(m_tau);
    gsl_vector_free(m_x);
    gsl_vector_free(m_res);
    m_res = nullptr;
    throw invalid_argument(
        "LinearSolver: sistema singular sem interseção única.");
  }

  gsl_linalg_QR_lssolve(m, m_tau, b, m_x, m_res);

  res = new Point(gsl_vector_get(m_x, 0), gsl_vector_get(m_x, 1));

  gsl_vector_free(m_tau);
  gsl_vector_free(m_x);

  return res;
}

string LinearSolver::getIncognitas(void) {
  ostringstream o;
  o.precision(2);

  o << endl << "Incógnitas: " << endl;
  if (!m)
    return o.str();
  for (unsigned int i = 0; i < sto; i++) {
    for (int j = 0; j < 2; j++)
      o << gsl_matrix_get(m, i, j) << endl;
    o << endl;
  }
  return o.str();
}

string LinearSolver::getIndependentes(void) {
  ostringstream o;
  o.precision(2);

  o << endl << "Indepententes: " << endl;
  if (!b)
    return o.str();
  for (unsigned int i = 0; i < sto; i++)
    o << gsl_vector_get(b, i) << endl;
  return o.str();
}

string LinearSolver::getResidual(void) {
  ostringstream o;
  o.precision(2);

  o << endl << "Residual: " << endl;
  if (!m_res)
    return o.str();
  for (unsigned int i = 0; i < sto; i++)
    o << gsl_vector_get(m_res, i) << endl;
  return o.str();
}

LinearSolver::~LinearSolver() {
  if (b)
    gsl_vector_free(b);
  if (m_res)
    gsl_vector_free(m_res);
  if (m)
    gsl_matrix_free(m);
  // delete res;
}
