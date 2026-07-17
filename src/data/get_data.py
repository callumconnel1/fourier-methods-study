from pathlib import Path

from fourier_study import data


PROJECT_ROOT = Path(__file__).resolve().parents[2]
OUTPUT_PATH = PROJECT_ROOT / "data" / "raw" / "1d_stock_data.parquet"


tickers = ["SPY", "NVDA", "AAPL", "GOOG", "MSFT", "AMZN"]

stock_data = data.get_stock_data(tickers)
stock_data = data.calc_log_prices(tickers=tickers, data=stock_data)

print(stock_data.tail())

OUTPUT_PATH.parent.mkdir(parents=True, exist_ok=True)
stock_data.to_parquet(OUTPUT_PATH)

print(f"Saved data to: {OUTPUT_PATH}")