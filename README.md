# Electronic Market Making Engine

### EUR/USD Electronic Market-Making Simulator

An academic C++ project focused on stochastic market modelling, quoting strategies, inventory management, and hedging.

---

## 1. Project Overview

This project aims to develop an electronic market-making simulator for the EUR/USD currency pair.

A market maker provides liquidity to the market by simultaneously displaying two quotes:

- **Bid**: the price at which the market maker buys euros.
- **Ask**: the price at which the market maker sells euros.

The objective is to earn revenue from the spread between buying and selling prices while controlling market risk, inventory exposure, and hedging costs.

The simulator is designed to:

- Generate stochastic EUR/USD price paths.
- Simulate the arrival of client orders.
- Calculate Bid and Ask quotes.
- Model clients' responses to the quotes.
- Simulate trade execution.
- Track the market maker's USD cash and EUR inventory.
- Manage inventory risk through quote adjustments and hedging.
- Calculate the final portfolio value and P&L.

The project is developed incrementally through five main versions.

## 2. Project Roadmap

| Version | Main features |
|---|---|
| V1 | Basic market-making simulator with a fixed spread |
| V2 | Dynamic spread adjusted to market volatility |
| V3 | Inventory management and reservation price |
| V3 bis | Probabilistic client quote acceptance |
| V4 | Inventory hedging and hedging-cost accounting |
| V5 | Backtesting, Monte Carlo simulation, and parameter optimisation (planned) |

Each version builds on the previous one while preserving the existing architecture.

---

## 3. Market Modelling

### 3.1. EUR/USD price dynamics

The EUR/USD exchange rate is modelled using a Geometric Brownian Motion (GBM):

$$
dS_t=\mu S_tdt+\sigma S_tdW_t
$$

Where:

- $S_t$: EUR/USD exchange rate.
- $\mu$: instantaneous drift.
- $\sigma$: volatility.
- $W_t$: standard Brownian motion.

The exact discretisation used to simulate the price is:

$$
S_{t+\Delta t}
=
S_t\exp\left[
\left(\mu-\frac{\sigma^2}{2}\right)\Delta t
+\sigma\sqrt{\Delta t}Z_t
\right]
$$

where:

$$
Z_t\sim\mathcal N(0,1)
$$

This method generates synthetic EUR/USD price paths while ensuring that simulated prices remain positive.

### 3.2. Client order-flow generation

Client order arrivals follow a Poisson process with intensity $\lambda$.

The number of orders over a time interval of length $T$ follows:

$$
N_T\sim\mathcal P(\lambda T)
$$

The inter-arrival times follow an exponential distribution:

$$
\Delta T_i\sim\mathcal E(\lambda)
$$

Each order contains:

- An arrival timestamp.
- A direction (BUY or SELL).
- A quantity expressed in EUR.

Order quantities are sampled from a uniform distribution:

$$
Q_i\sim\mathcal U(Q_{\min},Q_{\max})
$$

The order-direction convention is:

| Direction | Client action | Market-maker action |
|---|---|---|
| BUY | Buys EUR | Sells EUR at the Ask |
| SELL | Sells EUR | Buys EUR at the Bid |

The probability assigned to each direction can be configured to represent either balanced or imbalanced client order flow.

---

## 4. V1 – Fixed-Spread Market Making

The first version provides the basic simulation framework.

The market maker displays a fixed, symmetric spread around the market mid-price.

Let $m_t$ denote the mid-price and $s_0$ the total spread:

$$
Bid_t=m_t-\frac{s_0}{2}
$$

$$
Ask_t=m_t+\frac{s_0}{2}
$$

In this version, all client orders are fully executed against the market maker's quotes.

### Inventory updates

Let $q_t$ denote the EUR inventory and $C_t$ the USD cash balance.

If the client sells euros:

$$
q_{t+1}=q_t+Q
$$

$$
C_{t+1}=C_t-Bid_tQ
$$

If the client buys euros:

$$
q_{t+1}=q_t-Q
$$

$$
C_{t+1}=C_t+Ask_tQ
$$

This version provides the foundation for testing the execution engine and validating the financial cash-flow calculations.

---

## 5. V2 – Volatility-Adjusted Dynamic Spread

The second version retains the V1 simulation engine but replaces the fixed spread with a dynamic spread.

The objective is to adapt quote width to current market conditions.

### 5.1. Volatility estimation

Log returns are calculated as:

$$
r_t=\ln\left(\frac{S_t}{S_{t-1}}\right)
$$

Volatility is estimated using an Exponentially Weighted Moving Average (EWMA).

The variance update is:

$$
\hat{\sigma}_{t+1}^2
=
\alpha\hat{\sigma}_t^2
+
(1-\alpha)r_t^2
$$

where:

$$
0<\alpha<1
$$

The estimated volatility is:

$$
\hat{\sigma}_t=\sqrt{\hat{\sigma}_t^2}
$$

The parameter $\alpha$ controls how quickly the estimate reacts to new market observations.

### 5.2. Dynamic spread calculation

The spread now depends on estimated volatility:

$$
s_t=\min(s_{\max},s_{\min}+k\hat{\sigma}_t)
$$

Where:

- $s_{\min}$: minimum spread.
- $s_{\max}$: maximum spread.
- $k$: volatility sensitivity coefficient.
- $\hat{\sigma}_t$: estimated volatility.

The quotes are:

$$
Bid_t=m_t-\frac{s_t}{2}
$$

$$
Ask_t=m_t+\frac{s_t}{2}
$$

As volatility increases, the spread widens, providing additional protection against market-price movements.

---

## 6. V3 – Inventory Management and Reservation Price

The third version introduces active inventory management.

A market maker holding a large long or short EUR position may want to reduce its exposure. To encourage this, quotes are no longer necessarily centred on the market mid-price.

### 6.1. Reservation price

The reservation price is inspired by the Avellaneda–Stoikov model:

$$
r_t=m_t-q_t\gamma\hat{\sigma}_t^2(T-t)
$$

Where:

- $m_t$: market mid-price.
- $q_t$: signed EUR inventory.
- $\gamma$: risk-aversion parameter.
- $\hat{\sigma}_t^2$: estimated variance.
- $T-t$: remaining time horizon.

The parameter $\gamma$ represents the market maker's risk aversion.

**When inventory is positive:**

$$
q_t>0
$$

The market maker holds a long EUR position. Its reservation price decreases, shifting its quotes down and making its Ask more attractive to clients buying euros.

**When inventory is negative:**

$$
q_t<0
$$

The market maker is short EUR. Its reservation price increases, encouraging it to buy euros from clients selling euros.

### 6.2. Quote construction

The dynamic spread from V2 is retained.

Quotes are now centred on the reservation price:

$$
Bid_t=r_t-\frac{s_t}{2}
$$

$$
Ask_t=r_t+\frac{s_t}{2}
$$

This version uses a simplified reservation-price rule inspired by Avellaneda–Stoikov. It is not a full implementation of the optimal model.

---

## 7. V3 bis – Probabilistic Client Quote Acceptance

In previous versions, client orders were always executed.

V3 bis introduces a behavioural model to represent the client's decision when faced with the market maker's quotes.

The client first submits an order. The market maker then calculates its quotes, after which the client decides whether to accept the quote and maintain the order or withdraw it.

### 7.1. Acceptance probability

The acceptance probability is modelled using an exponential function:

$$
P(\text{acceptance})=e^{-k\delta}
$$

Where:

- $k$: client price-sensitivity parameter.
- $\delta$: distance between the relevant quote and the market mid-price.

For a client buying EUR:

$$
\delta_{Ask}=Ask_t-m_t
$$

For a client selling EUR:

$$
\delta_{Bid}=m_t-Bid_t
$$

To ensure that the probability remains between 0 and 1, the distance is floored at zero:

$$
P(\text{acceptance})
=
e^{-k\max(0,\delta)}
$$

A uniform random variable is then generated:

$$
U\sim\mathcal U(0,1)
$$

The decision rule is:

$$
U<P(\text{acceptance})
$$

- If the condition is satisfied, the client accepts the quote and the order is executed.
- Otherwise, the client rejects the quote and no trade takes place.

### 7.2. Time consistency

The quote calculation and the client's acceptance decision use market information available at the order-arrival timestamp.

No future market information is used to make the acceptance decision.

This assumption keeps the simulation temporally consistent.

---

## 8. V4 – Inventory Hedging

The fourth version introduces an inventory-hedging policy.

In previous versions, the market maker managed its exposure mainly by adjusting its quotes. V4 also allows it to trade directly in the market to reduce its inventory.

### 8.1. Partial hedging

The signed EUR quantity to hedge is defined as:

$$
h_t=-\beta q_t
$$

Where:

- $h_t$: signed EUR quantity traded during the hedge.
- $q_t$: inventory before hedging.
- $\beta$: proportion of inventory hedged.

The parameter $\beta$ belongs to:

$$
0\leq\beta\leq1
$$

Interpretation:

| Value of $\beta$ | Hedging policy |
|---|---|
| 0 | No hedging |
| 0.25 | Hedge 25% of inventory |
| 0.50 | Hedge 50% of inventory |
| 0.75 | Hedge 75% of inventory |
| 1 | Full hedging |

The inventory after hedging is:

$$
q_{t+1}=q_t+h_t
$$

Substituting $h_t$:

$$
\boxed{q_{t+1}=(1-\beta)q_t}
$$

The parameter $\beta$ is configured by the market maker's hedging policy.

### 8.2. Cash update

A hedge involves an actual currency exchange.

The hedging cost is defined as:

$$
C_{\text{hedge}}=c_h|h_t|
$$

Where $c_h$ is the unit hedging-cost rate.

The cash variation is:

$$
\boxed{\Delta Cash=-h_tS_t-c_h|h_t|}
$$

Where:

- $S_t$: EUR/USD exchange rate at the time of hedging.
- $h_t>0$: buying euros.
- $h_t<0$: selling euros.

The first term represents the cash flow generated by the hedge transaction. The second term represents the hedging fee.

Both terms are required for consistent P&L accounting.

### 8.3. Hedging sequence

Hedging takes place after every accepted client trade.

The sequence is:

1. The client submits an order.
2. The market maker calculates its quotes.
3. The client accepts or rejects the quote.
4. If accepted, the execution engine executes the client order.
5. Inventory and cash are updated.
6. The hedging model calculates the hedge quantity.
7. The hedge is executed at the market price.
8. Inventory and cash are updated, including hedging costs.

No hedge is performed when a client order is rejected.

### 8.4. Distinction between gamma and beta

These two parameters have different purposes:

| Parameter | Function |
|---|---|
| $\gamma$ | Controls risk aversion and quote skew |
| $\beta$ | Controls the proportion of inventory actively hedged |

Gamma affects the market maker's quoting behaviour, whereas beta directly affects its exposure through hedging.

---

## 9. P&L Calculation

The initial inventory and initial cash balance are always zero.

Since the portfolio is valued in USD, the final P&L is calculated as:

$$
\boxed{PnL_T=Cash_T+q_TS_T}
$$

Where:

- $Cash_T$: final USD cash balance.
- $q_T$: final EUR inventory.
- $S_T$: final EUR/USD exchange rate.

This calculation includes:

- Cash flows from client transactions.
- Cash flows from hedging transactions.
- Hedging costs.
- The mark-to-market value of the remaining EUR inventory.

Because the initial portfolio value is zero, the final portfolio value is equal to the final P&L.

---

## 10. Software Architecture

The project is developed in C++ using an object-oriented architecture.

The main classes and their responsibilities are:

| Class | Responsibility |
|---|---|
| `BrownianMotion` | Generates EUR/USD price paths |
| `OrderFlowSimulator` | Generates client orders |
| `Order` | Represents a client order |
| `Quote` | Stores Bid and Ask quotes |
| `MarketMaker` | Calculates quotes and manages risk parameters |
| `FixedSpreadStrategy` | Calculates a fixed spread |
| `DynamicSpreadStrategy` | Calculates a volatility-adjusted spread |
| `VolatilityEstimator` | Estimates EWMA volatility |
| `ClientResponseModel` | Models the client's probabilistic acceptance decision |
| `ExecutionOrderEngine` | Executes client orders |
| `Inventory` | Manages EUR inventory and USD cash |
| `InventoryHedgingModel` | Calculates and applies inventory hedges |
| `PnLCalculator` | Calculates final P&L |
| `MarketSimulator` | Orchestrates the simulation |
| `SimulationResult` | Stores simulation performance indicators |

`MarketSimulator` coordinates the different components and manages the simulation workflow.

---

## 11. Simulation Metrics

The simulator tracks several performance indicators.

### Number of trades

$$
N_{\text{trades}}
$$

Number of accepted and executed client orders.

### Acceptance rate

$$
AcceptanceRate=
\frac{N_{\text{trades}}}{N_{\text{orders}}}
$$

### Average spread

$$
\overline{s}=
\frac{1}{N_{\text{trades}}}
\sum_{i=1}^{N_{\text{trades}}}s_i
$$

### Average absolute inventory

This metric is calculated from inventory observations associated with executed trades.

It provides an indication of the market maker's average exposure.

### Final P&L

$$
PnL_T=Cash_T+q_TS_T
$$

These indicators can be used to compare different market-making and hedging configurations.

---

## 12. Simulation Parameters

The main configurable parameters include:

| Parameter | Description |
|---|---|
| `spot` | Initial EUR/USD price |
| `mu` | Drift of the price process |
| `sigma` | Volatility of the price process |
| `T` | Simulation horizon |
| `lambda` | Client order arrival intensity |
| `p` | Probability associated with an order direction |
| `quantityLimits` | Minimum and maximum client order quantities |
| `s0` | Fixed spread in V1 |
| `smin` | Minimum spread in V2 |
| `smax` | Maximum spread in V2 |
| `k` | Spread sensitivity to volatility |
| `alpha` | EWMA parameter |
| `gamma` | Market maker's risk aversion |
| `clientSensitivity` | Client price-sensitivity parameter |
| `beta` | Proportion of inventory hedged |
| `hedgingCostRate` | Unit hedging-cost rate |

Parameter values must be calibrated consistently with the units used in the model and the scenarios being tested.

---

## 13. Building and Running the Project

The project uses CMake for configuration and compilation.

From the project root directory:

```bash
cmake -S . -B build
cmake --build build
```

The generated executable can then be run from the build directory, depending on the CMake target configuration.

Simulation parameters are configured in the main program (`main.cpp`).

---

## 14. Current Model Limitations

The simulator currently relies on several simplifying assumptions:

- The EUR/USD exchange rate follows a Geometric Brownian Motion.
- Client order arrivals follow a Poisson process.
- Order quantities are sampled from a predefined range.
- Accepted client orders are fully executed.
- Client decisions are represented by a simplified probabilistic model.
- Hedging takes place immediately after each accepted client trade.
- Hedge execution occurs at the available market price.
- Latency, order-book depth, and adverse selection are not yet modelled.

The reservation-price model is a simplified approximation inspired by Avellaneda–Stoikov.

These assumptions provide a functional starting point before introducing more realistic market mechanisms.

---

## 15. V5 – Future Developments

The next version will focus on backtesting, statistical comparison, and strategy optimisation.

Planned developments include:

- Monte Carlo simulations.
- Generation of multiple market-price paths.
- Comparison of V1, V2, V3, and V4 strategies on identical scenarios.
- Analysis of P&L distributions.
- Calculation of P&L volatility and maximum drawdown.
- Analysis of average and maximum inventory.
- Measurement of total hedging volume and hedging costs.
- Optimisation of parameters $k$, $\gamma$, and $\beta$.
- Analysis of the trade-off between profitability and risk.

The ultimate objective is to build a tool that can quantitatively compare different market-making strategies and identify suitable parameter configurations for different market environments.

---

## 16. References

1. Avellaneda, M. and Stoikov, S. (2008). *High-frequency trading in a limit order book market with inventory risk*. Quantitative Finance, 8(3), 217–224.
2. Cartea, Á., Jaimungal, S. and Penalva, J. (2015). *Algorithmic and High-Frequency Trading*. Cambridge University Press.
3. Cont, R. and de Larrard, A. (2013). *Price dynamics in a Markovian limit order market*. SIAM Journal on Financial Mathematics, 4(1), 1–25.

---

**Electronic Market Making Engine — Global Markets**

*Academic Project — December 2026*