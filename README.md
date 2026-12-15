# FXMarketMakingSimulator
# Electronic Market Making Engine

### EUR/USD electronic market making simulator in C++

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)
![Build](https://img.shields.io/badge/Build-CMake-green.svg)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow.svg)

## Project Overview

**Electronic Market Making Engine** is an academic project carried out in the field of *Global Markets*. It consists of developing, in C++, an electronic market making simulator for the currency pair **EUR/USD**.

Market making consists of simultaneously providing a buying price (*Bid*) and a selling price (*Ask*) to market participants. The market maker seeks to capture the spread between these two prices while controlling the risks linked to market fluctuations and the accumulation of positions.

The objective is to progressively build a simulation engine capable of:

- Generating stochastic trajectories of the EUR/USD exchange rate.
- Simulating the arrival of client orders.
- Building the market maker's Bid and Ask quotes.
- Simulating order execution.
- Tracking euro positions and dollar cash.
- Calculating profit and loss (*P&L*).
- Developing and comparing several market making strategies.
- Analyzing performance and risk using Monte Carlo simulations.

The project is developed in **C++**, with a modular architecture that allows new features to be added progressively.

---

## Project Progress

The development is organized into successive versions. Each version extends the previous simulator.

| Version | Main Feature | Description |
|---|---|---|
| **V1** | Basic simulator | Stochastic price, client order flow, fixed spread, execution and P&L calculation. |
| **V2** | Dynamic spread | Adaptation of the spread width according to market volatility. |
| **V3** | Inventory management | Adjustment of the reservation price according to the market maker's exposure. |
| **V3 bis** | Probabilistic client acceptance | Modeling the client's decision to accept or reject the market maker's quote. |
| **V4** | Hedging | Reduction of inventory through hedging operations, taking their costs into account. |
| **V5** | Backtesting and optimization | Statistical comparison of strategies, risk analysis and parameter optimization. |

### V1: Building the Basic Simulator

The first version forms the foundation of the project. It relies on two stochastic processes.

**EUR/USD price modeling**

The exchange rate follows a Geometric Brownian Motion:

$$dS_t = \mu S_t \, dt + \sigma S_t \, dW_t$$

Its exact discretization is:

$$S_{t+\Delta t} = S_t \exp\left[\left(\mu - \frac{\sigma^2}{2}\right)\Delta t + \sigma\sqrt{\Delta t}\, Z_t\right]$$

with $Z_t \sim \mathcal{N}(0,1)$.

**Client order generation**

The time between two consecutive order arrivals follows an exponential distribution with intensity $\lambda$:

$$
\Delta T_i \sim\text{Exp}(\lambda)
$$

Each order has an arrival time, a direction (buy or sell) and a quantity expressed in euros.

**Fixed-spread quotes**

The market maker displays two symmetric prices around the mid price:

$$Bid_t = m_t - \frac{s}{2} \qquad Ask_t = m_t + \frac{s}{2}$$

**Execution and portfolio management**

When a client sells euros, the market maker buys euros at the Bid. When a client buys euros, the market maker sells euros at the Ask.

The simulator updates the USD cash, the EUR inventory and the portfolio value:

$$V_t = C_t + q_t m_t$$

The P&L is calculated relative to the initial value:

$$PnL_t = V_t - V_0$$

### V2: Volatility-Adjusted Spread

The second version introduces a dynamic quoting strategy. The spread changes according to the estimated market volatility.

Log returns are calculated from successive prices:

$$r_t = \ln\left(\frac{S_t}{S_{t-\Delta t}}\right)$$

Volatility can be estimated using a rolling window or an EWMA estimator.

The dynamic spread is defined by:

$$s_t = \min(s_{\max},\ s_0 + k\,\widehat{\sigma}_t)$$

where:

- $s_0$ is the minimum spread;
- $s_{\max}$ is the maximum spread;
- $\widehat{\sigma}_t$ is the estimated volatility;
- $k$ controls the sensitivity of the spread to volatility.

The objective is to widen quotes when the market becomes more volatile and tighten them when market conditions are calmer. In this version, the spread remains symmetric around the mid price.

### V3: Inventory Management and Reservation Price

The third version introduces a strategy that is sensitive to the market maker's position.

A market maker holding a long euro position seeks to reduce its exposure. Conversely, a market maker holding a short position seeks to buy euros.

The center of the quotes is shifted using a reservation price inspired by the Avellaneda-Stoikov model:

$$r_t = m_t - q_t \gamma \widehat{\sigma}_t^2 (T-t)$$

where:

- $m_t$ is the mid price;
- $q_t$ is the inventory in euros;
- $\gamma$ is the risk aversion;
- $\widehat{\sigma}_t$ is the estimated volatility;
- $T-t$ is the remaining horizon.

The quotes become:

$$Bid_t = r_t - \frac{s_t}{2} \qquad Ask_t = r_t + \frac{s_t}{2}$$

The dynamic spread from V2 is kept, but the quotes are no longer necessarily centered on the mid price.

### V3 bis: Probabilistic Client Acceptance

V3 bis extends the inventory-aware quoting strategy introduced in V3. The reservation price and dynamic spread are preserved, but client orders are no longer executed automatically.

When a client order arrives, the market maker provides a Bid and an Ask quote. The client then decides whether to accept the relevant quote. The acceptance decision is modeled probabilistically according to the competitiveness of the price.

For a client buying euros, the relevant quote is the market maker's Ask. For a client selling euros, the relevant quote is the market maker's Bid.

The quote distances from the mid price are:

$$\delta_{\text{ask}} = Ask_t - m_t$$

$$\delta_{\text{bid}} = m_t - Bid_t$$

A first acceptance model can be defined as:

$$P(\text{accept}) = \exp(-k\max(0,\delta))$$

where:

- $\delta$ is the distance of the relevant quote from the mid price;
- $k > 0$ controls the client's sensitivity to price competitiveness;
- the maximum with zero prevents the probability from exceeding one when a quote is better than the mid price.

The acceptance decision is simulated using a uniform random variable:

$$U \sim \mathcal{U}(0,1)$$

The client accepts the quote if:

$$U < P(\text{accept})$$

If the client accepts, the order is passed to the execution engine and the market maker's cash and inventory are updated. Otherwise, no trade takes place.

This version models the client's acceptance or rejection of a quote. It does not model a discretionary rejection by the market maker. The parameter $k$ must be calibrated; the exponential function is a simplified behavioral assumption rather than a universal market law.

**Interaction with inventory management**

The reservation price introduced in V3 shifts the Bid and Ask according to the market maker's inventory. In V3 bis, this shift also changes the competitiveness of the quotes and therefore their acceptance probabilities. The inventory can consequently evolve differently for different values of the risk-aversion parameter $\gamma$.

The main indicators include the acceptance rate, number of executed trades, average absolute inventory, maximum absolute inventory and final P&L.

### V4: Inventory Hedging

The fourth version adds a hedging mechanism.

When the inventory exceeds a predefined threshold, the market maker can execute a trade on the market to reduce its exposure.

A partial hedge can be defined by:

$$h_t = -\beta q_t$$

with $\beta \in [0,1]$.

The inventory after hedging becomes:

$$q_t^{\text{after}} = q_t + h_t$$

The hedging cost is modeled by:

$$C_{\text{hedge}} = c_h \, |h_t|$$

This version makes it possible to study the trade-off between reducing inventory risk and hedging costs.

### V5: Backtesting, Comparison and Optimization

The final version turns the simulator into a quantitative tool for strategy analysis.

Several market scenarios will be built by varying:

- Volatility.
- Client flow imbalance.
- Order arrival intensity.
- Average trade size.
- Hedging costs.

Strategies V1 to V4 will be evaluated on the same price paths and the same order flows, so that comparisons are meaningful. Where relevant, the same random scenarios and random seeds should also be used to make comparisons reproducible.

The main indicators studied will be:

| Indicator | Description |
|---|---|
| Final P&L | Financial result at the end of the simulation. |
| Average P&L | Average performance over several simulations. |
| P&L volatility | Dispersion of financial results. |
| Maximum drawdown | Maximum loss from a previous peak of the portfolio. |
| Average absolute inventory | Average exposure of the market maker. |
| Maximum absolute inventory | Maximum observed exposure. |
| Number of trades | Total number of executed orders. |
| Client acceptance rate | Proportion of client orders that accept the displayed quote. |
| Hedging cost | Total cost of hedging operations. |

An objective function can be used to search for the most suitable parameters:

$$\max_{\theta} \ \mathbb{E}[PnL_T] - \lambda \operatorname{Var}(PnL_T)$$

The objective is to study the trade-off between profitability, market risk and inventory exposure.

---

## Technical Architecture

The project follows a modular C++ architecture that separates the different responsibilities of the simulator.

### File Organization

```text
FXMarketMakingSimulator/
│
├── include/
│   ├── market/
│   │   ├── BrownianMotion.h
│   │   ├── MarketData.h
│   │   └── VolatilityEstimator.h
│   │
│   ├── orders/
│   │   ├── Order.h
│   │   └── OrderFlowSimulator.h
│   │
│   ├── execution/
│   │   ├── Quote.h
│   │   ├── Trade.h
│   │   ├── MarketMaker.h
│   │   ├── ExecutionOrderEngine.h
│   │   └── HedgingEngine.h
│   │
│   ├── portfolio/
│   │   ├── Inventory.h
│   │   └── Amount.h
│   │
│   ├── analytics/
│   │   ├── PnLCalculator.h
│   │   ├── PerformanceAnalyzer.h
│   │   └── BacktestingEngine.h
│   │
│   ├── simulation/
│   │   └── MarketSimulator.h
│   │
│   └── common/
│       └── CurrencyPair.h
│
├── src/
│   ├── market/
│   ├── orders/
│   ├── execution/
│   ├── portfolio/
│   ├── analytics/
│   ├── simulation/
│   └── main.cpp
│
├── tests/
├── results/
├── CMakeLists.txt
└── README.md
```

*The tree shows the target organization of the project, which will evolve as the different versions are implemented.*

### Main Components

| Component | Responsibility |
|---|---|
| `BrownianMotion` | Generation of EUR/USD price paths. |
| `MarketData` | Storage of market data. |
| `OrderFlowSimulator` | Generation of client order arrivals and characteristics. |
| `MarketMaker` | Calculation of Bid and Ask quotes. |
| `Quote` | Representation of quotes. |
| `ClientAcceptanceModel` | Simulation of the client's decision to accept or reject a quote (V3 bis). |
| `ExecutionOrderEngine` | Execution of orders accepted by the client. |
| `Inventory` | Tracking of the euro inventory. |
| `PnLCalculator` | Portfolio valuation and P&L calculation. |
| `VolatilityEstimator` | Volatility estimation (V2). |
| `HedgingEngine` | Management of hedging operations (V4). |
| `PerformanceAnalyzer` | Calculation of performance and risk indicators. |
| `BacktestingEngine` | Comparison of strategies across several scenarios (V5). |

---

## Technologies Used

- **C++**: Object-oriented programming and development of the simulation engine.
- **CMake**: Configuration and compilation of the project.
- **C++ Standard Library**: Data structures, random number generation and numerical computations.
- **Git / GitHub**: Version control and development tracking.

---

## Building

The project uses CMake.

```bash
git clone <REPOSITORY_URL>
cd FXMarketMakingSimulator

cmake -S . -B build
cmake --build build
```

These commands configure the project and build the targets defined in `CMakeLists.txt`.

---

## Financial Conventions

The units used in the simulator are as follows:

| Variable | Unit |
|---|---|
| EUR/USD price | USD per EUR |
| Inventory | EUR |
| Cash | USD |
| Order quantity | EUR |
| P&L | USD |
| Spread | USD per EUR |

Random seeds are configurable to ensure the reproducibility of simulations and tests.

---

## Learning Objectives

This project allows you to practice several concepts from quantitative finance and programming:

- Foreign exchange market and how market making works.
- Geometric Brownian motion and stochastic simulation.
- Poisson processes and probability distributions.
- Historical volatility estimation and EWMA.
- Dynamic quoting strategies.
- Reservation price model inspired by Avellaneda-Stoikov.
- Probabilistic client acceptance and quote competitiveness.
- Inventory management and hedging.
- Portfolio valuation and P&L calculation.
- Backtesting and Monte Carlo simulations.
- Analysis of the risk-return trade-off.
- Object-oriented programming and software design in C++.

---

## Conclusion

Electronic Market Making Engine aims to progressively build an electronic market making simulator, from a basic engine with a fixed spread to an environment that allows comparing and optimizing different quoting strategies.

The project emphasizes stochastic modeling, inventory risk management and quantitative performance evaluation, while relying on a modular C++ software architecture.