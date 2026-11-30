
// Problem bits in the collar's "flags" value, in words.
const PROBLEMS = [
  [1 << 0, 'Some sensor data was lost during the recording'],
  [1 << 1, 'Movement sensor not working'],
  [1 << 2, 'No GPS position in this recording'],
  [1 << 3, 'Microphone not working'],
  [1 << 5, 'Cow temperature not available'],
  [1 << 6, 'Temperature probe disconnected or damaged'],
  [1 << 7, 'Sensor reading (ADC) error'],
  [1 << 9, 'Sound too loud for the microphone'],
]

// Average movement (ODBA, mg) -> level. Provisional
// limits: adjust them after field data is reviewed.
const MOVEMENT_LOW_MG = 50
const MOVEMENT_HIGH_MG = 200

function movementLevel(blocks) {
  const values = blocks
    .map((block) => block.odba_mg)
    .filter((value) => Number.isFinite(value))

  if (values.length === 0) return null

  const average =
    values.reduce((sum, value) => sum + value, 0) /
    values.length

  if (average < MOVEMENT_LOW_MG) return 'Low (resting)'
  if (average < MOVEMENT_HIGH_MG) return 'Medium'
  return 'High'
}

function problemList(flags) {
  if (!Number.isFinite(flags)) return []

  return PROBLEMS
    .filter(([bit]) => (flags & bit) !== 0)
    .map(([, text]) => text)
}

function formatValue(value) {
  if (value === null || value === undefined) {
    return 'N/A'
  }

  if (typeof value === 'boolean') {
    return value ? 'Yes' : 'No'
  }

  if (typeof value === 'object') {
    return JSON.stringify(value)
  }

  return String(value)
}

function DataTable({ data }) {
  return (
    <table className="telemetry-table">
      <tbody>
        {Object.entries(data).map(([key, value]) => (
          <tr key={key}>
            <th>{key.replaceAll('_', ' ')}</th>
            <td>{formatValue(value)}</td>
          </tr>
        ))}
      </tbody>
    </table>
  )
}

export default function TelemetryDetails({
  reading,
  onClose,
}) {
  if (!reading) return null

  const telemetry = reading.telemetry ?? {}

  const {
    blocks = [],
    loudness_db = [],
    ...summary
  } = telemetry

  const movement = movementLevel(blocks)
  const problems = problemList(telemetry.flags)

  const overview = {
    'Cow temperature':
      reading.cow_temperature_c == null
        ? 'N/A'
        : `${Number(reading.cow_temperature_c).toFixed(1)}°C`,
    'Movement level': movement ?? 'N/A',
    'Sounds detected':
      telemetry.sound_events ?? 'N/A',
    'GPS satellites':
      telemetry.gps_satellites ?? 'N/A',
  }

  return (
    <div className="telemetry-overlay">
      <div className="telemetry-dialog">
        <div className="details-heading">
          <div>
            <h2>Reading — Collar {reading.collar_id}</h2>
            <small>
              {new Date(
                reading.created_at
              ).toLocaleString()}
            </small>
          </div>

          <button
            className="close-button"
            onClick={onClose}
            aria-label="Close reading details"
          >
            ×
          </button>
        </div>

        <DataTable data={overview} />

        <h3>Collar status</h3>

        {problems.length > 0 ? (
          <ul className="problem-list">
            {problems.map((text) => (
              <li key={text}>{text}</li>
            ))}
          </ul>
        ) : (
          <p>
            {Object.keys(summary).length > 0
              ? 'All sensors working.'
              : 'Not available for this older reading.'}
          </p>
        )}

        {Object.keys(summary).length > 0 && (
          <details className="technical-data">
            <summary>
              Technical data (for the CowNect team)
            </summary>

            <DataTable data={summary} />

            {blocks.map((block, index) => (
              <div
                key={index}
                className="telemetry-block"
              >
                <h4>Block {index + 1}</h4>
                <DataTable data={block} />
              </div>
            ))}

            {loudness_db.length > 0 && (
              <>
                <h4>Loudness per second (dB)</h4>
                <DataTable
                  data={Object.fromEntries(
                    loudness_db.map((value, index) => [
                      `Second ${index + 1}`,
                      value,
                    ])
                  )}
                />
              </>
            )}
          </details>
        )}
      </div>
    </div>
  )
}
